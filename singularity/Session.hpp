#pragma once
#include "Factory.hpp"
#include <juce_audio_formats/juce_audio_formats.h>
#include <stdexcept>
namespace sg {
namespace j=juce;
struct Session{Sound sound;Score song;};
constexpr int maxClip=48000*12;
inline void check(bool v){if(!v)throw std::runtime_error("Incomplete or invalid Singularity session");}
// A local, versioned little-endian format. Never copy raw structs, owners or voices to disk.
struct Fields{
    j::MemoryOutputStream* out=nullptr;j::MemoryInputStream* in=nullptr;
    void bytes(void* ptr,size_t n){
        if(out)check(out->write(ptr,n));else check(in->read(ptr,int(n))==int(n));
    }
    void operator()(int& v,int lo,int hi){
        if(out)out->writeInt(v);else v=in->readInt();
        check(v>=lo && v<=hi);
    }
    void operator()(float& x,float lo=0,float hi=1){
        if(out)out->writeFloat(x);else x=in->readFloat();
        check(std::isfinite(x) && x>=lo && x<=hi);
    }
    void text(std::string& str){
        int n=int(str.size());(*this)(n,0,4096);str.resize(n);bytes(str.data(),n);
    }
    void patch(Patch& p){
        auto& f=*this;
        for(auto& a:p.slot){
            f(a.kind,0,7);f(a.role,0,8);f(a.bus,0,4);f(a.wave,0,5);f(a.unison,1,16);
            f(a.root,0,127);f(a.mode,0,3);f(a.env,0,7);f(a.level);f(a.pan,-1,1);f(a.coarse,-48,48);
            f(a.fine,-100,100);f(a.detune,0,2);f(a.width);f(a.phase);f(a.track,0,2);f(a.velocity);
            f(a.colour);f(a.grain,.005f,1);f(a.spray);f(a.drift);f(a.begin);f(a.end);check(a.end>a.begin);f(a.frequencyMod);
            for(auto& w:a.warp){f(w.type,0,6);f(w.amount);}
            for(int i=0;i<6;++i){auto& o=a.op[i];f(o.ratio,.01f,32);f(o.index,0,4);f(o.feedback,0,.95f);f(o.decay,0,40);f(o.target,0,i);}
            for(float& x:a.partial)f(x,-1,1);
        }
        for(auto& b:p.bus){f(b.type,0,5);f(b.send,0,2);f(b.cutoff,20,22000);f(b.resonance);f(b.drive);f(b.level);}
        for(auto& e:p.extra){f(e.shape,0,5);f(e.gain);f(e.tune,-48,48);}
        for(auto& e:p.env){f(e.attack,.001f,12);f(e.decay,.001f,12);f(e.sustain);f(e.release,.001f,12);}
        for(auto& l:p.lfo){f(l.rate,.01f,32);f(l.shape,0,3);f(l.sync,0,1);}
        for(auto& c:p.curve){f(c.steps,1,16);f(c.rate,.01f,32);for(auto& x:c.value)f(x,-1,1);}
        for(auto& x:p.randomRate)f(x,.01f,32);
        for(auto& m:p.link){f(m.source,0,Macro+15);f(m.dest,0,Strain-1);f(m.amount,-4,4);}
        for(auto& x:p.macro)f(x);
        f(p.roles,0,1);f(p.transpose,-36,36);f(p.bpm,40,240);f(p.poly,1,128);f(p.mono,0,1);f(p.bendRange,1,48);
        f(p.glide,0,4);
        auto& e=p.fx;f(e.delay);f(e.time,.03125f,4);f(e.feedback,0,.94f);f(e.room);f(e.size,0,.98f);
        f(e.chorus);f(e.colour);f(e.drive);f(e.compress);f(e.width,0,2);f(e.output,0,1.5f);
        for(auto& w:e.wet)f(w);f(e.bypass,0,1);
    }
    void hit(Hit& h){
        auto& f=*this;f(h.id,1,2000000000);f(h.gesture,0,2000000000);f(h.key,0,127);f(h.trigger,0,127);f(h.root,0,127);
        f(h.role,0,6);f(h.rank,0,127);f(h.count,1,128);f(h.order,0,127);check(h.rank<h.count && h.order<h.count);
        f(h.pass,0,15);f(h.channel,0,15);f(h.velocity);
    }
    void visit(Session& session){
        auto& f=*this;auto& s=session.sound;auto& song=session.song;
        int magic=0x33475356;f(magic,0x31475356,0x33475356);check(magic==0x31475356 || magic==0x32475356 || magic==0x33475356);
        text(s.name);text(s.category);text(s.description);patch(s.patch);
        for(auto& frame:s.wave.amp)for(auto& x:frame)f(x,-1,1);
        for(auto& frame:s.wave.phase)for(auto& x:frame)f(x,-1,1);
        for(auto& z:s.assets.zones){f(z.low,0,127);f(z.high,z.low,127);f(z.soft,0,127);f(z.loud,z.soft,127);f(z.root,0,127);}
        for(auto& ref:s.assets.samples){
            std::shared_ptr<SampleData> data;
            if(in)data=std::make_shared<SampleData>();
            int n=out?int(ref->audio.size()):0,sr=out?ref->rate:0;f(n,64,maxClip);f(sr,8000,192000);
            if(in){data->audio.resize(n);data->rate=sr;ref=data;}
            if(out)check(out->write(ref->audio.data(),n*sizeof(float)));else bytes(data->audio.data(),n*sizeof(float));
            for(float x:ref->audio)check(std::isfinite(x)&&std::abs(x)<=4);
            for(int i=0;i<frames;++i)for(int k=0;k<harmonics;++k){
                float x=ref->spectrum[i][k];f(x);if(in)data->spectrum[i][k]=x;
            }
        }
        f(song.rate,8000,192000);f(song.count,0,maxNotes);
        for(int i=0;i<song.count;++i){
            auto& n=song.notes[i];hit(n.hit);
            if(out){out->writeInt64(n.start);out->writeInt64(n.length);}
            else{n.start=in->readInt64();n.length=in->readInt64();}
            check(n.start>=0 && n.length>0 && n.start<song.rate*600LL && n.length<=song.rate*600LL);
            for(int j=0;j<i;++j)check(song.notes[j].hit.id!=n.hit.id);
        }
        if(magic>=0x32475356){
            f(song.moves,0,maxMotion);
            for(int i=0;i<song.moves;++i){
                auto& m=song.motion[i];if(out)out->writeInt64(m.frame);else m.frame=in->readInt64();
                check(m.frame>=0 && m.frame<=song.rate*600LL && (!i||song.motion[i-1].frame<=m.frame));
                f(m.id,0,79);f(m.value,m.id>=16 && m.id%4==3?-1.f:0.f,1.f);
            }
        }
        if(magic>=0x33475356){
            f(s.defined,0,15);f(s.locks,0,63);f(s.x);f(s.y);
            for(int i=0;i<4;++i)if(s.defined&(1<<i))patch(s.corners[i]);
            auto& v=s.pattern;f(v.division,4,32);check(std::has_single_bit(unsigned(v.division)));
            f(v.order,0,3);f(v.repeats,1,16);f(v.rotate,0,1);f(v.swing,0,.6f);f(v.gate,.05f,1.8f);
            for(auto& x:v.velocity)f(x);
        }
        int finish=0x21444e45;f(finish,0x21444e45,0x21444e45);
        if(in){check(in->isExhausted());s.rebuild();song.sort();}
    }
};
inline bool saveSession(const j::File& file,const Session& input){
    try{
        auto copy=std::make_unique<Session>(input);
        j::MemoryOutputStream bytes;Fields{&bytes,nullptr}.visit(*copy);
        return file.replaceWithData(bytes.getData(),bytes.getDataSize());
    }catch(...){return false;}
}
inline bool loadSession(const j::File& file,Session& target){
    try{
        if(file.getSize()>16000000 || file.getSize()<128)return false;
        j::MemoryBlock bytes;check(file.loadFileAsData(bytes));
        auto result=std::make_unique<Session>();j::MemoryInputStream stream(bytes,false);
        Fields{nullptr,&stream}.visit(*result);target=std::move(*result);return true;
    }catch(...){return false;}
}
inline std::shared_ptr<const SampleData> importClip(const j::File& f,int key){
    j::AudioFormatManager fm;fm.registerBasicFormats();
    std::unique_ptr<j::AudioFormatReader> reader(fm.createReaderFor(f));
    if(!reader || reader->lengthInSamples<64 || reader->lengthInSamples>maxClip ||
        reader->sampleRate<8000 || reader->sampleRate>192000 || reader->numChannels>2)return {};
    int n=int(reader->lengthInSamples);j::AudioBuffer<float> raw(reader->numChannels,n);
    if(!reader->read(&raw,0,n,0,true,true))return {};
    auto d=std::make_shared<SampleData>();d->audio.resize(n);d->rate=int(reader->sampleRate);
    for(int i=0;i<n;++i){
        float x=.5f*(raw.getSample(0,i)+raw.getSample(raw.getNumChannels()-1,i));
        if(!std::isfinite(x) || std::abs(x)>4)return {};
        d->audio[i]=x;
    }
    analyse(*d,key);return d;
}
// Type 0 interchange keeps written pitch and timing. Channel separation preserves overlapping
// note-offs for the same pitch. Role, rank and macro metadata remain in the native file.
inline bool exportMidi(const j::File& path,const Session& s){
    j::MidiMessageSequence events;
    auto& score=s.song;if(!score.count)return false;
    constexpr int division=960;int bpm=s.sound.patch.bpm;
    double factor=double(division)*bpm/(60*score.rate);
    events.addEvent(j::MidiMessage::tempoMetaEvent(int(std::round(60000000./bpm))));
    array<array<int64_t,16>,128> finish{};
    for(int i=0;i<score.count;++i){
        auto& n=score.notes[i];auto& h=n.hit;int channel=h.channel;
        int64_t start=std::llround(n.start*factor),end=std::max<int64_t>(start+1,std::llround((n.start+n.length)*factor));
        int tries=0;
        while(finish[h.key][channel]>start){
            if(++tries>=16)return false;
            channel=(channel+1)%16;
        }
        finish[h.key][channel]=end;
        events.addEvent(j::MidiMessage::noteOn(channel+1,h.key,std::max(h.velocity,1.f/127)).withTimeStamp(double(start)));
        events.addEvent(j::MidiMessage::noteOff(channel+1,h.key).withTimeStamp(double(end)));
    }
    events.sort();j::MidiFile file;file.setTicksPerQuarterNote(division);file.addTrack(events);
    j::MemoryOutputStream data;if(!file.writeTo(data,0))return false;
    return path.replaceWithData(data.getData(),data.getDataSize());
}
inline bool wav(const j::File& file,const Session& state,int solo=-1,int sr=48000){
    if(!state.song.count)return false;
    j::TemporaryFile temp(file);
    std::unique_ptr<j::OutputStream> stream=temp.getFile().createOutputStream();
    if(!stream)return false;
    auto writer=j::WavAudioFormat{}.createWriterFor(stream,j::AudioFormatWriterOptions{}.withSampleRate(sr).withNumChannels(2).withBitsPerSample(24));
    if(!writer)return false;
    Engine engine;engine.prepare(float(sr));engine.configure(state.sound.patch);
    Player player;player.start(sr,solo);
    j::AudioBuffer<float> buffer(2,512);
    auto total=(state.song.end()*sr)/state.song.rate+sr*3;
    for(int64_t start=0;start<total;start+=512){
        int n=int(std::min<int64_t>(512,total-start));
        for(int i=0;i<n;++i){
            player.tick(engine,state.sound,state.song);auto x=engine.sample(state.sound);
            buffer.setSample(0,i,x.l);buffer.setSample(1,i,x.r);
        }
        if(!writer->writeFromAudioSampleBuffer(buffer,0,n))return false;
    }
    writer.reset();return temp.overwriteTargetFileWithTemporary();
}
}
