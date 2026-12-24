#pragma once
#include "Engine.hpp"
namespace sg {
// A short bank of original pitched sources. No disk access, downloaded media or host content.
inline void analyse(SampleData& clip,int key){
    const int n=std::min(4096,int(clip.audio.size()));
    double freq=hz(float(key))/clip.rate;
    for(int f=0;f<frames;++f){
        auto offset=(clip.audio.size()-n)*f/(frames-1);float total=.0001f;
        for(int i=1;i<=harmonics;++i){
            float sumC=0,sumS=0;
            double step=tau*i*freq,cosD=std::cos(step),sinD=std::sin(step),c=1,s=0;
            for(int j=0;j<n;++j){
                double x=clip.audio[offset+j]*(.5-.5*std::cos(tau*j/n));
                sumC+=float(x*c);sumS+=float(x*s);
                double tmp=c*cosD-s*sinD;s=s*cosD+c*sinD;c=tmp;
            }
            float a=std::hypot(sumC,sumS);
            clip.spectrum[f][i-1]=a;total+=a;
        }
        for(float& x:clip.spectrum[f])x/=total;
    }
}
inline Bank initialBank(){
    Bank bank;bank.table=std::make_shared<Atlas>(Wave{});
    for(int j=0;j<4;++j){
        auto clip=std::make_shared<SampleData>();auto key=bank.zones[j].root;
        clip->audio.resize(clip->rate*2);uint32_t seed=40519;
        for(int i=0;i<clip->audio.size();++i){
            float t=float(i)/clip->rate,p=t*hz(float(key));
            float body=.62f*sine(p)+.19f*sine(2.001f*p)*std::exp(-t*2)+.11f*sine(3*p);
            if(j==0)body+=.14f*sine(.5f*p+.003f*sine(t*2));
            if(j==1)body+=.23f*sine(5.04f*p)*std::exp(-13*t);
            if(j==2)body=.51f*sine(p)+.22f*sine(2*p)+.16f*sine(3*p+.14f*sine(t));
            if(j==3)body=.42f*sine(p)+.28f*sine(1.004f*p)+.14f*sine(4*p);
            clip->audio[i]=(body+.08f*noise(seed)*std::exp(-t*52))*sat(t*400)*std::exp(-t*(j<2?1.8f:.4f));
        }
        analyse(*clip,key);bank.samples[j]=clip;
    }
    return bank;
}
inline std::vector<Sound> factory(){
    Bank bank=initialBank();std::vector<Sound> list;list.reserve(12);
    auto sound=[&](std::string name,std::string category,std::string description)->Patch&{
        Sound& s=list.emplace_back();s.name=name;s.category=category;s.description=description;
        s.assets=bank;return s.patch;
    };
    auto voice=[](Patch& p,int slot,int kind,float level,int tune=0,int role=0)->Slot&{
        auto& a=p.slot[slot];a.kind=kind;a.level=level;a.coarse=float(tune);a.role=role;
        a.bus=slot;a.env=slot;a.root=48+slot*12;return a;
    };
    {
        auto& p=sound("Felt and Glass","Keys","Hold C, then add G/B. Listen for the bell on the first G4 and the round second G4.");
        auto& a=voice(p,0,Operators,.74f);a.colour=.26f;a.op[1]={1,.45f,0,6,1};
        voice(p,1,Sample,.37f).mode=0;
        auto& c=voice(p,2,Operators,.64f,12,Fifth);c.op[1]={3.003f,.52f,0,3.8f,1};c.colour=.58f;
        voice(p,3,Analog,.35f,0,Root);
        p.env[0]={.004f,1.42f,.27f,.37f};p.env[1]={.002f,.8f,0,.18f};
        p.env[2]={.003f,.86f,.055f,.27f};p.env[3]={.016f,1.6f,.5f,.42f};
        p.fx.room=.15f;p.fx.delay=.04f;p.link[0]={Velocity,ColourA,.14f};p.link[1]={Macro,ColourC,.38f};
    }
    {
        auto& p=sound("Understory","Bass","A centered sub under a detuned saw. Turn macro 1 to open the upper edge.");
        p.mono=1;p.glide=.07f;
        voice(p,0,Analog,.51f,-12).wave=2;voice(p,1,Table,.25f).unison=2;
        p.bus[0].cutoff=390;p.bus[0].drive=.42f;p.bus[1].cutoff=1350;
        p.extra[0].gain=.72f;p.extra[0].tune=-24;
        p.fx.delay=p.fx.room=p.fx.chorus=0;p.link[0]={Macro,Filter,.68f};p.link[1]={Lfo,ColourB,.25f};
    }
    {
        auto& p=sound("Porch Light","Lead","Slide into a melody. Add air with pressure and raise the wheel for brightness.");
        auto& a=voice(p,0,Additive,.75f);a.partial={1,.27f,.18f,.36f,.24f,.09f,0,0,.13f};
        auto& b=voice(p,1,Analog,.23f);b.wave=5;b.unison=3;b.detune=.06f;
        p.bus[1].cutoff=1650;p.bus[1].resonance=.6f;p.mono=1;p.glide=.11f;
        p.link[0]={Pressure,LevelB,.34f};p.link[1]={Wheel,Filter,.5f};p.link[2]={Macro,ColourA,.65f};p.extra[2].gain=.028f;
    }
    {
        auto& p=sound("Slow Tide","Pad","Hold a chord for eight bars. Dry mode makes the table movement easy to hear.");
        auto& a=voice(p,0,Table,.56f);a.colour=.15f;a.unison=5;a.detune=.12f;
        auto& b=voice(p,1,Spectral,.53f,12);b.unison=3;b.detune=.04f;
        p.env[0]=p.env[1]={1.1f,2,.81f,2.2f};p.lfo[0]={1.f/32,0,1};
        p.link[0]={Lfo,ColourA,.7f};p.link[1]={Lfo,ColourB,-.44f};p.link[2]={Macro,Filter,-.8f};
        p.fx.room=.42f;p.fx.size=.86f;
    }
    {
        auto& p=sound("Thumbprint","Pluck","A short woody attack with a little variation between strikes.");
        voice(p,0,Multi,.94f).mode=0;voice(p,1,Table,.4f,12);
        p.link[0]={Random,ColourB,.32f};p.link[1]={Macro,LevelB,.3f};p.env[0]=p.env[1]={.002f,.39f,0,.19f};p.fx.delay=.15f;
    }
    {
        auto& p=sound("Paper Choir","Texture","Synthetic vowel study. Drop a sung note onto B and set its root to use your own voice.");
        auto& a=voice(p,0,Additive,.54f);a.partial={.52f,.12f,.64f,.32f,.07f,.04f,.08f,.3f,.22f,.15f};a.unison=4;
        auto& b=voice(p,1,Granular,.66f);b.unison=3;b.spray=.14f;b.grain=.14f;
        p.env[0]=p.env[1]={.37f,2,.73f,.95f};p.link[0]={Lfo,ColourB,.14f};p.link[1]={Macro,ColourB,.48f};
        p.lfo[0].rate=.21f;p.fx.room=.52f;p.fx.size=.86f;
    }
    {
        auto& p=sound("Orchestra in Rain","Texture","Synthetic strings. Shape the bow with macro 1 and distance with macro 2.");
        auto& a=voice(p,0,Analog,.37f);a.wave=2;a.unison=6;a.detune=.15f;
        voice(p,1,Multi,.31f);voice(p,2,Spectral,.37f,12);p.extra[2]={1,.11f,0};
        p.bus[0].cutoff=1750;p.env[0]=p.env[1]=p.env[2]={.4f,1,.74f,1.4f};
        p.link[0]={Macro,LevelA,.25f};p.link[1]={Macro+1,Filter,-.55f};p.link[2]={Lfo,ColourC,.39f};
        p.lfo[0].rate=.1f;p.fx.room=.43f;
    }
    {
        auto& p=sound("Glass Elevator","Pattern","Repeat a chord. Its first four passes bring up an octave answer.");
        voice(p,0,Table,.65f);voice(p,1,Operators,0,12);p.link[0]={Pass,LevelB,4.f};
        p.link[1]={Sequence,ColourA,.48f};p.link[2]={Macro,LevelB,.2f};p.curve[0].value={1,0,.55f,.3f,0,.9f,0,.65f};
        p.env[0]=p.env[1]={.006f,.49f,.21f,.4f};p.fx.delay=.44f;p.fx.feedback=.41f;
    }
    {
        auto& p=sound("Tin Roof","Mallet","Metal and a short wooden strike. Raise macro 1 for a more brittle attack.");
        auto& a=voice(p,0,Operators,.78f);a.op[1]={2.718f,1.2f,.04f,6,1};a.op[2]={1.37f,.64f,.08f,8,2};
        voice(p,1,Sample,.36f).mode=0;p.env[0]={.002f,.85f,0,.48f};p.env[1]={.002f,.12f,0,.09f};
        p.link[0]={Macro,ColourA,.69f};p.fx.room=.35f;
    }
    {
        auto& p=sound("Last Train","Atmosphere","Synthetic source study. Drop field audio on A and move macro 1 to scan through it.");
        auto& a=voice(p,0,Granular,.75f,-12);a.grain=.23f;a.spray=.23f;a.unison=4;a.detune=.24f;
        voice(p,1,Analog,.26f,-12).wave=1;p.extra[2]={1,.09f,0};p.bus[0].type=3;p.bus[0].cutoff=920;
        p.env[0]=p.env[1]={.57f,2,.63f,2.2f};p.fx.room=.55f;p.fx.size=.9f;p.fx.delay=.31f;
        p.link[0]={Macro,ColourA,.55f};p.link[1]={Lfo,Filter,.46f};p.lfo[0].rate=.1f;
    }
    sound("Initial","Utility","A dry sine wave. Choose any source to start a new sound.").fx.bypass=1;
    return list;
}
}
