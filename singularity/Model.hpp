#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>
#include <string>
#include <numbers>
#include <utility>

namespace sg {
using std::array;
constexpr float tau=2*std::numbers::pi_v<float>;
constexpr int maxNotes=2048, frames=8, harmonics=32, cycle=2048, layers=4;
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float wrap(float x){return x-std::floor(x);}
inline float mix(float a,float b,float t){return a+t*(b-a);}
inline float sine(float p){return std::sin(p*tau);}
inline float hz(float n){return 440*std::exp2((n-69)/12);}
inline float noise(uint32_t& v){v^=v<<13;v^=v>>17;v^=v<<5;return (int32_t)v*(1.f/2147483648.f);}
enum Kind{Table,Analog,Sample,Multi,Granular,Spectral,Additive,Operators};
enum Role{Plain,Root,Third,Fifth,Seventh,Extension,Custom};
enum Route{LevelA,LevelB,LevelC,LevelD,ColourA,ColourB,ColourC,ColourD,Pitch,Filter,Pan,Gain,Strain};
enum Signal{Velocity,Key,Position,Order,Trigger,Interval,Degree,Pass,Random,Wheel,Pressure,
            Slide,Bend,Age,Lfo,Env=Lfo+8,Sequence=Env+8,RandomHold=Sequence+4,MultiCurve=RandomHold+4,Macro=MultiCurve+4};
struct Hit {
    int id=0,gesture=0,key=60,trigger=60,root=60,role=Plain,rank=0,count=1,order=0,pass=0,channel=0;
    float velocity=.8f;
    bool operator==(const Hit&) const=default;
};
struct Note {Hit hit; int64_t start=0, length=1;};
// Stable IDs 0..15 are macros. 16..79 are four controls per MIDI channel.
struct Motion {int64_t frame=0;int id=0;float value=0;};
constexpr int maxMotion=4096;
struct Score {
    int moves=0;
    array<Motion,maxMotion> motion{};
    int count=0,rate=48000;
    array<Note,maxNotes> notes{};
    int64_t end()const{int64_t e=0;for(int i=0;i<count;++i)e=std::max(e,notes[i].start+notes[i].length);return e;}
    void sort(){std::stable_sort(notes.begin(),notes.begin()+count,[](auto&a,auto&b){return a.start<b.start;});}
};
// Every engine uses the same immutable written pitch, gesture and role metadata.
inline Hit chord(int which,int rank,int gesture,int first,int pass=0){
    constexpr int pitches[][3]={{60,64,67},{59,62,67},{57,60,64},{53,57,60}};
    constexpr int roots[]={60,55,57,53};
    constexpr int roles[][3]={{Root,Third,Fifth},{Third,Fifth,Root},{Root,Third,Fifth},{Root,Third,Fifth}};
    return {first+rank,gesture,pitches[which][rank],roots[which],roots[which],roles[which][rank],rank,3,rank,pass,0,.76f};
}
inline Score example(int rate=48000,int bpm=94){
    Score s;s.rate=rate;auto beat=[&](double b){return int64_t(std::llround(b*60*rate/bpm));};
    auto play=[&](int index,double at,double length,int pass,double spread=0.){
        int first=s.count+1;
        for(int j=0;j<3;++j){
            auto h=chord(index,j,first,first,pass);
            s.notes[s.count++]={h,beat(at+j*spread),beat(length-j*spread)};
        }
    };
    play(0,0,3,0); play(1,2,3,0);
    play(0,6,5,1); play(1,8,1,1);
    play(2,12,1.75,0,.0625);play(3,14,1.75,0,.0625);
    play(0,16,2.75,2,.125);play(1,19,1,2,.125);play(2,20,2,1,.125);play(3,22,3,1,.125);
    return s;
}
struct Envelope{float attack=.007f,decay=.6f,sustain=.45f,release=.38f;};
struct Warp{int type=0;float amount=0;};
struct Op{float ratio=1,index=0,feedback=0,decay=0;int target=0;};
struct Slot{
    int kind=Analog,role=0,bus=0,wave=0,unison=1,root=60,mode=1,env=0;
    float level=0,pan=0,coarse=0,fine=0,detune=.1f,width=.5f,phase=0,track=1,velocity=.75f;
    float colour=.3f,grain=.11f,spray=.1f,drift=0,begin=0,end=1,frequencyMod=0;
    array<Warp,3> warp{};
    array<Op,6> op{{{1,1,0,0,0},{2,.55f,0,2,1},{3,0,0,0,2},{4,0,0,0,1},{5,0,0,0,4},{6,0,0,0,1}}};
    array<float,harmonics> partial{{1,0,.35f,0,.15f,0,.08f}};
};
struct Bus{int type=1,send=0;float cutoff=9000,resonance=.15f,drive=0,level=1;};
struct Link{int source=Velocity,dest=LevelA;float amount=0;};
struct Shape{float rate=1;int shape=0,sync=0;};
struct Curve{
    int steps=8;float rate=2;array<float,16> value{{0,.25f,.5f,.75f,1,.5f,.25f,0}};
};
struct Extras{int shape=0;float gain=0,tune=-12;};
struct Fx{
    float delay=.09f,time=.75f,feedback=.33f,room=.2f,size=.69f,chorus=.06f,
          colour=.5f,drive=0,compress=0,width=1,output=.7f;
    array<float,3> wet{{1,.5f,0}};
    int bypass=0;
};
struct Patch{
    array<Slot,layers> slot{};array<Bus,4> bus{};array<Extras,4> extra{};
    array<Envelope,8> env{};array<Shape,8> lfo{};
    array<Curve,8> curve{};array<float,4> randomRate{{1,2,4,8}};
    array<Link,48> link{};array<float,16> macro{};
    int roles=1,transpose=0,bpm=94,poly=32,mono=0,bendRange=2;
    float glide=0;Fx fx{};
    Patch(){slot[0].level=.70f;extra[1].tune=-24;}
};
struct Wave {
    array<array<float,harmonics>,frames> amp{},phase{};
    Wave(){for(int f=0;f<frames;++f)for(int k=0;k<harmonics;++k)
        amp[f][k]=k==0?1.f:std::pow(float(f)/(frames-1),1+k*.08f)/(k+1);}
};
struct Atlas{
    // Each octave carries a smaller harmonic set. The extra sample closes each cycle.
    array<array<array<float,cycle+1>,6>,frames> data{};
    explicit Atlas(const Wave& w){
        for(int f=0;f<frames;++f){
            float peak=.001f;
            array<float,cycle+1> temp{};
            for(int k=1;k<=harmonics;++k){
                for(int i=0;i<cycle;++i)temp[i]+=w.amp[f][k-1]*sine(float(k*i)/cycle+w.phase[f][k-1]);
                if((k&(k-1))==0){
                    temp[cycle]=temp[0];data[f][std::countr_zero(unsigned(k))]=temp;
                    for(float x:temp)peak=std::max(peak,std::abs(x));
                }
            }
            for(auto& band:data[f])for(float& v:band)v/=peak;
        }
    }
    float read(float phase,float colour,float inc)const{
        float t=colour*(frames-1);int a=std::min(frames-2,int(t));
        float p=phase*cycle;int i=std::min(cycle-1,int(p));
        int b=0;while(b<5 && inc*(2<<b)<=.448f)++b;
        auto at=[&](int f,int band){const auto& d=data[f][band];return mix(d[i],d[i+1],p-i);};
        auto scan=[&](int band){return mix(at(a,band),at(a+1,band),t-a);};
        float fade=sat((inc*(1<<b)-.37f)/.078f);
        return b && fade>0?mix(scan(b),scan(b-1),fade):scan(b);
    }
};
struct SampleData{
    int rate=48000;
    std::vector<float> audio;
    array<array<float,harmonics>,frames> spectrum{};
    float at(double p)const{
        if(!(p>=0 && p<audio.size()-1))return 0;
        auto i=size_t(p);return mix(audio[i],audio[i+1],float(p-i));
    }
};
struct Zone {int low=0,high=127,soft=0,loud=127,root=60;};
struct Bank{
    array<Zone,4> zones{{{0,53,0,127,48},{54,65,0,127,60},{66,77,0,127,72},{78,127,0,127,84}}};
    array<std::shared_ptr<const SampleData>,4> samples;
    std::shared_ptr<const Atlas> table;
};
struct Setup{Patch patch;Bank assets;};
struct Pattern{
    int division=8,order=0,repeats=1,rotate=1;
    float swing=.12f,gate=.74f;
    array<float,16> velocity{{.92f,.6f,.74f,.55f,.8f,.64f,.71f,.49f,.91f,.65f,.75f,.53f,.85f,.6f,.74f,.6f}};
};
struct Sound: Setup{
    Pattern pattern;
    array<Patch,4> corners{};int defined=0,locks=0;float x=.5f,y=.5f;
    std::string name="Initial",category="User",description;
    Wave wave;
    void rebuild(){assets.table=std::make_shared<Atlas>(wave);}
};
}
