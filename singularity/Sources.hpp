#pragma once
#include "Model.hpp"
namespace sg {
struct Stereo{
    float l=0,r=0;
    Stereo operator*(float v)const{return {l*v,r*v};}
    Stereo operator+(Stereo x)const{return {l+x.l,r+x.r};}
    Stereo& operator+=(Stereo x){l+=x.l;r+=x.r;return *this;}
};
inline Stereo pan(float x,float p){return {x*std::sqrt(.5f-.5f*p),x*std::sqrt(.5f+.5f*p)};}
inline float blep(float x,float d){
    if(x<d){float y=x/d-1;return -y*y;}
    if(x>1-d){float y=(x-1)/d+1;return y*y;}
    return 0;
}
inline float analogue(int wave,float p,float d,float colour){
    if(wave==0)return sine(p);
    if(wave==1)return 1-4*std::abs(p-.5f);
    if(wave==2 || wave==3)return (wave==2?1.f:-1.f)*(2*p-1-blep(p,d));
    float w=wave==4?.5f:.06f+.88f*colour;
    return ((p<w?1.f:-1.f)-(2*w-1)+blep(p,d)-blep(wrap(p-w),d))/(2*std::max(w,1-w));
}
inline float warp(float x,const Warp& w,float p){
    float a=w.amount;
    switch(w.type){
        case 1:return mix(x,std::tanh(x*(1+7*a)),a);
        case 2:return mix(x,sine(x*(.25f+a)),a);
        case 3:return mix(x,2*std::abs(x)-1,a);
        case 4:{float n=std::exp2(8-7*a);return mix(x,std::round(n*x)/n,a);}
        case 5:return mix(x,x*sine(3*p),a);
        case 6:return mix(x,x*(.5f+.5f*sine(2*p)),a);
        default:return x;
    }
}
struct Grain{float age=1,step=0;double centre=0;};
struct Osc{
    float phase=0,clock=1;double cursor=0;
    array<float,6> modPhase{},feedback{};
    array<Grain,4> grains{};
    int next=0;
    float pm(const Slot& s,float inc,float colour,float age){
        array<float,6> input{};float sum=0;
        for(int i=5;i>=0;--i){
            auto& op=s.op[i];
            float step=op.ratio*inc;
            float theta=modPhase[i]+feedback[i]*op.feedback;
            if(s.frequencyMod>0)step+=input[i]*inc;
            else theta+=input[i];
            float y=std::abs(step)<.48f?sine(theta)*op.index*(op.decay>0?std::exp(-age*op.decay):1):0;
            modPhase[i]=wrap(modPhase[i]+step);feedback[i]=std::clamp(y,-1.f,1.f);
            if(op.target>0 && op.target<=i)input[op.target-1]+=y*colour;
            else sum+=y;
        }
        return sum;
    }
    float sample(const SampleData& d,const Slot& s,double step){
        double lo=(d.audio.size()-2)*s.begin,hi=(d.audio.size()-2)*s.end;
        double len=std::max(1.,hi-lo);
        if(s.mode==0 && cursor>=len)return 0;
        double x=cursor;cursor+=step;
        if(s.mode==3){x=len-std::abs(std::fmod(x,len*2)-len);return d.at(lo+x);}
        if(s.mode==2)return d.at(hi-std::fmod(x,len));
        if(s.mode==0)return d.at(lo+x);
        double seam=std::min(len*.2,d.rate*.008);
        if(cursor>=len)cursor=seam+std::fmod(cursor-len,len-seam);
        x=std::fmod(x,len);
        if(x<len-seam)return d.at(lo+x);
        return mix(d.at(lo+x),d.at(lo+x+seam-len),float((x+seam-len)/seam));
    }
    float grain(const SampleData& d,const Slot& s,float rate,double step,float colour,uint32_t& seed){
        float y=0;
        if(clock>=1){
            clock-=1;
            auto& g=grains[next];next=(next+1)%4;
            g.age=0;g.step=1/(s.grain*rate);
            g.centre=(d.audio.size()-2)*sat(colour+noise(seed)*s.spray);
        }
        clock+=4/(s.grain*rate);
        for(auto& g:grains)if(g.age<1){
            double pos=g.centre+(g.age-.5f)*step/g.step;
            y+=d.at(pos)*(.25f-.25f*std::cos(g.age*tau));g.age+=g.step;
        }
        return y;
    }
    float run(const Slot& s,const Bank& assets,int lane,int zone,float hzIn,float rate,float age,
              float colour,uint32_t& seed){
        float inc=std::clamp(hzIn/rate,.000001f,.48f),p=phase;
        phase=wrap(phase+inc);float y=0;
        if(hzIn>rate*.48f)return 0;
        if(s.kind==Analog)y=analogue(s.wave,p,inc,colour);
        else if(s.kind==Table)y=assets.table->read(p,colour,inc);
        else if(s.kind==Operators)y=pm(s,inc,colour,age);
        else if(s.kind==Additive || s.kind==Spectral){
            float index=colour*(frames-1);int frame=std::min(frames-2,int(index));
            auto& bins=assets.samples[lane]->spectrum;
            for(int k=0;k<harmonics;++k){
                float ratio=float(k+1);
                if(ratio*inc>.47f)break;
                float a=s.kind==Additive?s.partial[k]*(1-colour*k/harmonics):mix(bins[frame][k],bins[frame+1][k],index-frame);
                if(a!=0)y+=a*sine(p*ratio);
            }
        }else{
            bool multi=s.kind==Multi;
            if(multi && zone<0)return 0;
            auto& d=*assets.samples[multi?zone:lane];
            double step=double(hzIn)/hz(float(multi?assets.zones[zone].root:s.root))*d.rate/rate;
            y=s.kind==Granular?grain(d,s,rate,step,colour,seed):sample(d,s,step);
        }
        for(auto& w:s.warp)if(w.type)y=warp(y,w,p);
        return y;
    }
};
struct FilterPair{
    struct SVF{
        float a=0,b=0;
        float run(float x,float g,float k,float norm,int type){
            float bp=(a+g*(x-b))*norm;
            float lp=b+g*bp;
            a=2*bp-a;b=2*lp-b;
            float hp=x-k*bp-lp;
            switch(type){case 1:return lp;case 2:return hp;case 3:return bp;case 4:return hp+lp;default:return lp-hp;}
        }
    }left,right;
    Stereo run(Stereo x,const Bus& bus,float factor,float rate){
        if(bus.drive>0){float gain=1+bus.drive*6;x={std::tanh(gain*x.l),std::tanh(gain*x.r)};}
        if(!bus.type)return x*bus.level;
        float g=std::tan((tau*.5f)*std::clamp(bus.cutoff*factor/rate,.0004f,.46f));
        float k=2-.193f*10*bus.resonance,n=1/(1+g*(g+k));
        return Stereo{left.run(x.l,g,k,n,bus.type),right.run(x.r,g,k,n,bus.type)}*bus.level;
    }
};
struct Echo{
    std::vector<float> line;int head=0;
    void init(int n){line.assign(n,0);head=0;}
    float tap(float delay)const{
        delay=std::clamp(delay,1.f,float(line.size()-2));
        int i=head-int(delay);if(i<0)i+=int(line.size());
        return mix(line[i],line[i?i-1:line.size()-1],delay-int(delay));
    }
    void push(float x){line[head]=x;if(++head>=int(line.size()))head=0;}
};
struct Rack{
    Echo dl,dr,cl,cr;array<Echo,4> comb;array<float,4> damp{};
    float rate=0,phase=0,peak=0,lowL=0,lowR=0,delayFrames=0;uint32_t clearFrames=0;
    void prepare(float sr){
        rate=sr;dl.init(int(sr*6+4));dr.init(int(sr*6+4));cl.init(int(sr*.04+4));cr.init(int(sr*.04+4));
        for(auto& c:comb)c.init(int(.11*sr+4));reset();
    }
    // Ignore stale taps until every cell they could read has been overwritten.
    void reset(){clearFrames=0;damp={};peak=phase=lowL=lowR=delayFrames=0;}
    Stereo run(Stereo dry,Stereo input,const Fx& fx,int tempo){
        float beat=60*rate/tempo;
        delayFrames=delayFrames==0?fx.time*beat:mix(delayFrames,fx.time*beat,.0007f);
        auto tap=[&](Echo& e,float d){return clearFrames>d+1?e.tap(d):0.f;};
        float osc=sine(phase);phase=wrap(phase+.34f/rate);
        Stereo swirl{tap(cl,rate*(.014f+osc*.003f)),tap(cr,rate*(.016f-osc*.003f))};
        cl.push(input.l);cr.push(input.r);
        Stereo echo{tap(dl,delayFrames),tap(dr,delayFrames)};
        dl.push(input.l+echo.r*fx.feedback);dr.push(input.r+echo.l*fx.feedback);
        constexpr float times[]={.0297f,.0371f,.0437f,.0531f};
        for(int j=0;j<4;++j)damp[j]=mix(damp[j],tap(comb[j],rate*times[j]),.4f);
        auto [a,b,c,d]=damp;
        float v=(input.l+input.r)*.28f,k=fx.size*.48f;
        comb[0].push(v+(a+b+c+d)*k);comb[1].push(v+(a-b+c-d)*k);
        comb[2].push(v+(a+b-c-d)*k);comb[3].push(v+(a-b-c+d)*k);
        if(clearFrames<rate*7)++clearFrames;
        if(!fx.bypass){
            dry+=swirl*fx.chorus+echo*fx.delay+Stereo{a+c,b+d}*fx.room;
            lowL=mix(lowL,dry.l,.12f);lowR=mix(lowR,dry.r,.12f);
            float tilt=fx.colour*2-1;
            auto process=[&](float x,float low){
                x+=tilt*(x-2*low)*.65f;
                return fx.drive>0?std::tanh(x*(1+fx.drive*6))/(1+2*fx.drive):x;
            };
            dry={process(dry.l,lowL),process(dry.r,lowR)};
            float m=(dry.l+dry.r)*.5f,side=(dry.l-dry.r)*.5f*fx.width;
            dry={m+side,m-side};
            peak=std::max({std::abs(dry.l),std::abs(dry.r),peak*(1-9/rate)});
            dry=dry*(1/(1+std::max(0.f,peak-.19f)*fx.compress*4));
        }
        return dry*fx.output;
    }
};
}
