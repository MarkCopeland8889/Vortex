#pragma once
#include "Sources.hpp"
namespace sg {
struct Expression{float wheel=0,pressure=0,slide=0,bend=0;};
struct Voice{
    Hit hit{};
    bool on=false,keyDown=false,held=false,sostenuto=false;
    int zone=-1;uint64_t age=0,tail=0;uint32_t seed=1;
    float chance=0,note=0,target=0,level=0;
    array<array<Osc,16>,4> oscillators{};
    array<float,8> envelope{},lastEnv{};
    array<float,4> extra{};
    array<float,Strain> modulation{};
    Stereo last{},steal{};int fade=0;
    void release(){
        keyDown=held=sostenuto=false;
        if(!tail){tail=1;lastEnv=envelope;}
    }
    void start(Hit h,const Setup& s,float previous,float sr){
        auto old=on?last:Stereo{};
        *this={};hit=h;keyDown=on=true;steal=old;fade=std::max(8,int(sr*.003f));
        target=float(hit.key);note=s.patch.mono && s.patch.glide>0 && previous>=0?previous:target;
        seed=uint32_t(std::abs(h.id))*2654435761u+73u;if(!seed)seed=7;
        chance=noise(seed);
        for(int a=0;a<4;++a){
            auto& slot=s.patch.slot[a];auto& z=s.assets.zones[a];int vel=int(h.velocity*127+.5f);
            if(zone<0 && h.key>=z.low && h.key<=z.high && vel>=z.soft && vel<=z.loud)zone=a;
            for(int i=0;i<16;++i){
                auto& o=oscillators[a][i];o.phase=wrap(slot.phase+i*.381966f);
                o.modPhase.fill(o.phase);
            }
        }
    }
    float source(int id,const Patch& p,float t,const Expression& ex,const array<float,16>& automation)const{
        const float fraction=1.f/std::max(1,hit.count-1);
        switch(id){
            case Velocity:return hit.velocity;case Key:return hit.key/127.f;
            case Position:return hit.rank*fraction;case Order:return hit.order*fraction;
            case Trigger:return hit.trigger/127.f;case Interval:return std::clamp((hit.key-hit.root)/12.f,-1.f,1.f);
            case Degree:return p.roles?hit.role/6.f:0;case Pass:return hit.pass/15.f;
            case Random:return chance;case Wheel:return ex.wheel;case Pressure:return ex.pressure;
            case Slide:return ex.slide;case Bend:return ex.bend;case Age:return std::min(t/4,1.f);
        }
        if(id<Env){
            auto l=p.lfo[id-Lfo];float x=wrap(t*l.rate*(l.sync?p.bpm/60.f:1));
            switch(l.shape){case 1:return 1-4*std::abs(x-.5f);case 2:return 2*x-1;case 3:return x<.5f?1.f:-1.f;default:return sine(x);}
        }
        if(id<Sequence)return envelope[id-Env];
        if(id>=RandomHold && id<MultiCurve){
            uint32_t v=unsigned(std::abs(hit.id))*3931u+unsigned(t*p.randomRate[id-RandomHold])*46131u+37;return noise(v);
        }
        if(id>=Macro){int i=id-Macro;return automation[i]>=0?automation[i]:p.macro[i];}
        int index=id<RandomHold?id-Sequence:id-MultiCurve+4;
        auto& c=p.curve[index];float step=t*c.rate*p.bpm/60.f;
        int a=int(step)%c.steps;
        return index<4?c.value[a]:mix(c.value[a],c.value[(a+1)%c.steps],wrap(step));
    }
    void tick(const Patch& p,float rate,const Expression& ex,const array<float,16>& automation){
        float t=float(age)/rate;bool active=false;
        for(int i=0;i<8;++i){
            auto e=p.env[i];
            if(tail)envelope[i]=lastEnv[i]*std::max(0.f,1-float(tail)/(rate*e.release));
            else envelope[i]=t<e.attack?t/e.attack:mix(1,e.sustain,sat((t-e.attack)/e.decay));
            if(envelope[i]>0)active=true;
        }
        if(tail && !active){on=false;last={};return;}
        if(!(age&15)){
            modulation.fill(0);
            for(auto& m:p.link)if(m.amount!=0)modulation[m.dest]+=m.amount*source(m.source,p,t,ex,automation);
        }
        ++age;if(tail)++tail;
        if(note!=target)note=p.glide>0?mix(note,target,std::min(1.f,5/(p.glide*rate))):target;
    }
    bool match(int role)const{
        if(!role)return true;
        if(role==7)return hit.rank==0;
        if(role==8)return hit.rank==hit.count-1;
        return role==hit.role;
    }
    void run(const Setup& setup,float sr,const Expression& ex,array<Stereo,5>& buses,int unisonMax,const array<float,16>& automation){
        auto& p=setup.patch;
        tick(p,sr,ex,automation);if(!on)return;
        float pitch=note+p.transpose+ex.bend*p.bendRange+12*modulation[Pitch];
        float t=float(age)/sr,gain=std::clamp(1+modulation[Gain],0.f,2.f)*.26f;
        Stereo current{};
        float fadeGain=fade?float(fade)/std::max(8,int(sr*.003f)):0;
        if(fade){buses[4]+=steal*fadeGain;--fade;}
        for(int a=0;a<4;++a){
            auto& s=p.slot[a];float levelHere=sat(s.level+modulation[a]);
            if(levelHere==0 || (p.roles && s.role && !match(s.role)))continue;
            int n=std::min(unisonMax,s.unison);
            float amp=gain*levelHere*envelope[s.env]*mix(1,hit.velocity,s.velocity)/std::sqrt(float(n));
            if(!amp)continue;
            float key=60+(pitch-60)*s.track+s.coarse+s.fine*.01f;
            if(s.drift)key+=s.drift*.15f*sine(t*.65f+chance);
            float colour=sat(s.colour+modulation[ColourA+a]);
            Stereo pair{};
            for(int i=0;i<n;++i){
                float x=n==1?0.f:2.f*i/(n-1)-1;
                float freq=hz(key+x*s.detune);
                float y=oscillators[a][i].run(s,setup.assets,a,zone,freq,sr,t,colour,seed);
                pair+=pan(y*amp,std::clamp(s.pan+x*s.width+modulation[Pan],-1.f,1.f));
            }
            buses[s.bus]+=pair;current+=pair;
        }
        for(int i=0;i<4;++i){
            auto e=p.extra[i];if(e.gain==0)continue;
            float x=0;
            if(i<2){float d=std::min(.45f,hz(pitch+e.tune)/sr);x=analogue(e.shape,extra[i],d,.3f);extra[i]=wrap(extra[i]+d);}
            else{
                x=noise(seed);extra[i]=mix(extra[i],x,.05f);
                if(e.shape==1)x=3*extra[i];
                if(e.shape==2)x-=extra[i];
                if(e.shape==3)x=std::round(x*3)/3;
                if(e.shape==4)x=std::abs(x)>.996f?x:0;
            }
            float y=x*gain*e.gain*envelope[0]*hit.velocity*.7f;
            Stereo pair{y,y};buses[i<2?4:0]+=pair;current+=pair;
        }
        last=current;level=std::max(level*.997f,std::abs(last.l)+std::abs(last.r));
    }
};
class Engine{
    std::vector<Voice> voices{128};
    array<FilterPair,4> filters{};
    array<Expression,16> expression{};
    array<float,16> automation{};
    array<bool,16> sustain{},sost{};
    Stereo dc{};float dcRate=0;
    Rack rack;float rate=48000,previous=-1,filterMod=0,protect=1;
    int limit=32,maxUnison=16;
public:
    int steals=0;uint64_t samples=0;
    int budget()const{return maxUnison;}
    void prepare(float sr){rate=sr;dcRate=1-std::exp(-tau*5/sr);rack.prepare(sr);panic();}
    void panic(){
        for(auto& v:voices)v.on=false;
        expression={};automation.fill(-1);sustain={};sost={};filters={};rack.reset();
        dc={};previous=-1;filterMod=0;protect=1;steals=0;samples=0;
    }
    void configure(const Patch& p){
        limit=p.mono?1:p.poly;
        int cost=0;for(auto& o:p.slot)cost+=o.level>0?(o.kind==Additive || o.kind==Spectral?4:1):0;
        maxUnison=std::clamp(1024/std::max(1,limit*cost),1,16);
        for(int i=limit;i<128;++i)if(voices[i].on && !voices[i].tail)voices[i].release();
    }
    void down(const Setup& s,Hit h){
        int choice=0;
        for(int j=0;j<limit;++j){
            auto& a=voices[j];auto& b=voices[choice];
            if(!a.on){choice=j;break;}
            if((a.tail!=0) != (b.tail!=0)?a.tail!=0:(a.level<b.level || (a.level==b.level && a.age>b.age)))choice=j;
        }
        auto& v=voices[choice];if(v.on)++steals;
        v.start(h,s,previous,rate);previous=float(h.key);
    }
    const Voice* find(int id)const{for(auto& v:voices)if(v.on && v.hit.id==id)return &v;return nullptr;}
    int active()const{int n=0;for(auto& v:voices)n+=v.on;return n;}
    void up(int id){
        for(auto& v:voices)if(v.on && v.hit.id==id && v.keyDown){
            v.keyDown=false;v.held=sustain[v.hit.channel];
            if(!v.held && !v.sostenuto)v.release();
        }
    }
    void pedal(bool value,bool selective=false,int channel=0){
        auto& state=selective?sost[channel]:sustain[channel];
        if(value==state)return;state=value;
        for(auto& v:voices)if(v.on && v.hit.channel==channel){
            if(selective)v.sostenuto=value&&v.keyDown;
            else v.held=value&&!v.tail;
            if(!v.keyDown && !v.sostenuto && !v.held)v.release();
        }
    }
    Expression& control(int channel){return expression[channel];}
    void clearAutomation(){automation.fill(-1);}
    void applyMacros(const array<float,16>& values){automation=values;}
    const array<float,16>& macroOverrides()const{return automation;}
    void automate(int id,float value){
        if(id<16){automation[id]=value;return;}
        auto& channel=expression[(id-16)/4];
        switch(id%4){
            case 0:channel.wheel=value;break; case 1:channel.pressure=value;break;
            case 2:channel.slide=value;break; case 3:channel.bend=value;break;
        }
    }
    Stereo sample(const Setup& s){
        auto& p=s.patch;array<Stereo,5> buses{};float fm=0;int n=0;
        for(auto& v:voices)if(v.on){
            v.run(s,rate,expression[v.hit.channel],buses,maxUnison,automation);fm+=v.modulation[Filter];++n;
        }
        filterMod=mix(filterMod,n?fm/n:0,.006f);
        float factor=std::exp2(std::clamp(filterMod*4.f,-9.f,9.f));Stereo main{},wet{};
        for(int i=0;i<4;++i){
            auto& b=p.bus[i];auto pair=filters[i].run(buses[i],b,factor,rate);
            main+=pair;wet+=pair*p.fx.wet[b.send];
        }
        Stereo out=rack.run(main,wet,p.fx,p.bpm)+buses[4]*p.fx.output;
        ++samples;
        if(!std::isfinite(out.l)||!std::isfinite(out.r)){panic();return {};}
        dc.l+=dcRate*(out.l-dc.l);dc.r+=dcRate*(out.r-dc.r);out.l-=dc.l;out.r-=dc.r;
        float peak=std::max(std::abs(out.l),std::abs(out.r));
        protect=std::min(1.f,protect+4/rate);
        if(peak*protect>.95f)protect=.95f/peak;
        return out*protect;
    }
};
// Score time is kept in the original capture clock. Playback never reruns a generator.
struct Player{
    struct Off{int id=0;int64_t frame=0;};
    array<Off,128> pending{};int count=0,next=0,move=0;int64_t frame=0;int rate=48000,solo=-1;bool running=false;
    void start(int sr,int isolate=-1){count=next=move=0;frame=0;rate=sr;solo=isolate;running=true;}
    void tick(Engine& engine,const Setup& setup,const Score& song){
        if(!running)return;
        for(int i=count-1;i>=0;--i)if(pending[i].frame<=frame){engine.up(pending[i].id);pending[i]=pending[--count];}
        auto at=[&](int64_t x){return (x*rate+song.rate/2)/song.rate;};
        while(move<song.moves && at(song.motion[move].frame)<=frame){
            auto& m=song.motion[move++];engine.automate(m.id,m.value);
        }
        while(next<song.count && at(song.notes[next].start)<=frame){
            int index=next++;if(solo>=0 && index!=solo)continue;
            auto& n=song.notes[index];
            if(count==int(pending.size())){engine.up(pending[0].id);pending[0]=pending[--count];}
            auto h=n.hit;h.id=-h.id;engine.down(setup,h);pending[count++]={h.id,std::max(frame+1,at(n.start+n.length))};
        }
        ++frame;running=count>0 || next<song.count || move<song.moves;
    }
};
}
