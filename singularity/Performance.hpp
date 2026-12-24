#pragma once
#include "Model.hpp"
namespace sg {
inline void captureScene(Sound& s,int index){
    s.corners[index]=s.patch;s.defined|=1<<index;
}
// Discrete settings, tuning and sample identities always follow the active instrument.
inline bool morph(Sound& s,float x,float y){
    if(s.defined!=15)return false;
    s.x=sat(x);s.y=sat(y);
    auto value=[&](auto get){
        auto a=get(s.corners[0]),b=get(s.corners[1]),c=get(s.corners[2]),d=get(s.corners[3]);
        return std::lerp(std::lerp(a,b,s.x),std::lerp(c,d,s.x),s.y);
    };
    auto& p=s.patch;
    for(int i=0;i<4;++i){
        if(!(s.locks&(1<<i))){
            auto& slot=p.slot[i];
            slot.level=value([i](auto& t){return t.slot[i].level;});
            slot.pan=value([i](auto& t){return t.slot[i].pan;});
            slot.colour=value([i](auto& t){return t.slot[i].colour;});
            slot.detune=value([i](auto& t){return t.slot[i].detune;});
            slot.width=value([i](auto& t){return t.slot[i].width;});
        }
        if(!(s.locks&16)){
            p.bus[i].cutoff=value([i](auto& t){return t.bus[i].cutoff;});
            p.bus[i].resonance=value([i](auto& t){return t.bus[i].resonance;});
            p.bus[i].drive=value([i](auto& t){return t.bus[i].drive;});
        }
    }
    if(!(s.locks&32)){
        p.fx.room=value([](auto& t){return t.fx.room;});p.fx.delay=value([](auto& t){return t.fx.delay;});
        p.fx.width=value([](auto& t){return t.fx.width;});p.fx.chorus=value([](auto& t){return t.fx.chorus;});
        p.fx.colour=value([](auto& t){return t.fx.colour;});p.fx.drive=value([](auto& t){return t.fx.drive;});
    }
    return true;
}
inline Score printPattern(const Pattern& pat,int bpm){
    Score song;int step=0;
    auto tick=[&](int pos){
        double beats=(pos+(pos%2?pat.swing:0.f))*4.0/pat.division;
        return int64_t(std::llround(song.rate*60.0*beats/bpm));
    };
    constexpr int order[4][6]={{0,1,2,0,1,2},{2,1,0,2,1,0},{0,1,2,1,0,1},{0,2,1,2,1,0}};
    for(int pass=0;pass<pat.repeats;++pass)for(int measure=0;measure<4;++measure){
        int how=(pat.order+(pat.rotate?pass:0))%4;
        for(int k=0;k<pat.division;++k){
            int rank=order[how][k%(how==2?4:6)];
            auto h=chord(measure,rank,pass*4+measure+1,1+step,pass);
            h.id=step+1;h.order=k%3;h.velocity=pat.velocity[k%16];
            int64_t start=tick(step++);if(h.velocity==0)continue;
            song.notes[song.count++]={h,start,std::max<int64_t>(1,std::llround((tick(step)-start)*pat.gate))};
        }
    }
    return song;
}
}
