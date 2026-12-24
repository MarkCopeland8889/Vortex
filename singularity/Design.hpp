#pragma once
#include "Session.hpp"
namespace sg {
// Deliberately small, offline grammar. No model, network requests, arbitrary paths or expressions.
struct Proposal{
    Sound candidate{};
    j::String error,matched;
    float peak=0,rms=0;
};
inline Proposal design(const Sound& original,int slot,j::String input){
    Proposal result;
    auto tokens=j::StringArray::fromTokens(input.toLowerCase()," ,.-\n\t","");tokens.removeEmptyStrings();tokens.removeDuplicates(false);
    j::StringArray types{"bass","pad","keys","bell","lead","pluck","organ","sample"};
    j::StringArray colours{"dark","warm","bright","wide","narrow","dry","wet","slow","short","gritty","clean","moving","soft"};
    j::StringArray ignore{"a","an","and","with","make","me","the","sound","synth","please"};
    int type=-1;
    for(auto& t:tokens){
        if(ignore.contains(t))continue;
        int i=types.indexOf(t);
        if(i>=0){
            if(type>=0){result.error="Choose one instrument at a time.";return result;}
            type=i;
        }else if(!colours.contains(t)){result.error="Unknown word '"+t+"'. Use the vocabulary below.";return result;}
        result.matched+=t+" ";
    }
    auto has=[&](const char* x){return tokens.contains(x);};
    if(type<0 && result.matched.isEmpty()){result.error="Enter a sound or a change first.";return result;}
    if((has("dry")&&has("wet"))||(has("narrow")&&has("wide"))||(has("slow")&&has("short"))||
       ((has("dark")||has("warm"))&&has("bright"))||(has("gritty")&&has("clean"))){
        result.error="Choose one direction for each setting.";return result;
    }
    auto& s=result.candidate;s=original;auto& p=s.patch;auto& a=p.slot[0];
    if(type>=0){
        p=Patch{};p.bpm=original.patch.bpm;p.transpose=original.patch.transpose;
        switch(type){
            case 0:a.kind=Analog;a.wave=2;a.coarse=-12;p.extra[0].gain=.53f;p.extra[0].tune=-24;
                   p.mono=1;p.bus[0].cutoff=470;p.fx.bypass=1;break;
            case 1:a.kind=Table;a.unison=4;a.width=.86f;a.detune=.12f;a.colour=.62f;p.fx.room=.35f;
                   p.env[0]={.47f,1.3f,.67f,1.7f};break;
            case 2:a.kind=Operators;a.op[1]={1,.7f,0,6,1};p.env[0]={.005f,1.6f,.22f,.3f};break;
            case 3:a.kind=Operators;a.op[1]={2.719f,.75f,0,3.1f,1};p.env[0]={.002f,1.9f,.015f,.94f};break;
            case 4:a.kind=Analog;a.wave=5;a.unison=2;a.detune=.05f;p.glide=.095f;p.mono=1;p.bus[0].cutoff=2350;break;
            case 5:a.kind=Table;a.colour=.88f;p.env[0]={.001f,.38f,0,.11f};p.fx.delay=.24f;break;
            case 6:a.kind=Additive;a.partial={1,.67f,.27f,.37f,0,.13f,0,.1f};p.env[0]={.003f,.02f,.93f,.1f};break;
            case 7:a.kind=Spectral;s.assets.samples[0]=original.assets.samples[slot];
                   s.assets.zones[0].root=a.root=original.patch.slot[slot].root;
                   p.link[1]={Lfo,ColourA,.28f};p.lfo[0].rate=.18f;break;
        }
        p.link[0]={Macro,Filter,.45f};
    }
    for(int i=0;i<4;++i){
        auto& v=p.slot[i];auto& b=p.bus[i];auto& e=p.env[i];
        if(has("dark"))b.cutoff*=.22f;
        if(has("warm")){b.cutoff*=.52f;b.drive=.11f;}
        if(has("bright"))b.cutoff*=2;
        b.cutoff=std::clamp(b.cutoff,40.f,20000.f);
        if(has("wide")){v.width=.92f;v.unison=std::max(3,v.unison);v.detune=.14f;}
        if(has("narrow")){v.width=0;v.pan=0;v.unison=1;}
        if(has("slow")){e.attack=.84f;e.release=1.6f;}
        if(has("short")){e.attack=.002f;e.decay=.24f;e.sustain=.01f;e.release=.09f;}
        if(has("soft")){v.level*=.72f;e.attack=std::max(.026f,e.attack);}
    }
    if(has("dry"))p.fx.bypass=1;
    if(has("wet")){p.fx.bypass=0;p.fx.room=.43f;p.fx.delay=.26f;p.fx.size=.83f;}
    if(has("gritty")){p.fx.bypass=0;p.fx.drive=.49f;}
    if(has("clean")){p.fx.drive=0;for(auto& b:p.bus)b.drive=0;}
    if(has("moving")){p.lfo[7]={.17f,0,0};p.link[47]={Lfo+7,Filter,.43f};p.link[46]={Lfo+7,Pan,.22f};}
    if(s.locks&16)p.bus=original.patch.bus;
    if(s.locks&32)p.fx=original.patch.fx;
    for(int i=0;i<4;++i)if(s.locks&(1<<i)){
        p.slot[i]=original.patch.slot[i];p.env[p.slot[i].env]=original.patch.env[p.slot[i].env];
        s.assets.samples[i]=original.assets.samples[i];s.assets.zones[i]=original.assets.zones[i];
    }
    s.name=result.matched.trim().toStdString();s.category="Local";
    s.description="Local recipe. Edit the result in Synth, Routing and Effects.";
    j::MemoryOutputStream bytes;Fields{&bytes,nullptr}.patch(p);
    Engine engine;engine.prepare(48000);engine.configure(p);for(int k=0;k<3;++k)engine.down(s,chord(0,k,1,1));
    double power=0;
    for(int n=0;n<18000;++n){
        auto x=engine.sample(s);power+=x.l*x.l+x.r*x.r;
        result.peak=std::max({result.peak,std::abs(x.l),std::abs(x.r)});
    }
    result.rms=float(std::sqrt(power/36000));
    if(engine.samples!=18000 || !std::isfinite(power) || result.rms<.00001f)result.error="Preview was silent or unstable. Choose another sound.";
    return result;
}
}
