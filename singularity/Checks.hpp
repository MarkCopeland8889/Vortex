#pragma once
#include "Session.hpp"
namespace sg{
inline bool verify(j::File dir,bool reopen){
    dir.createDirectory();j::String log;
    auto expect=[&](bool ok,j::String what){log+=(ok?"PASS ":"FAIL ")+what+"\n";check(ok);};
    bool ok=false;
    try{
        auto file=dir.getChildFile("Felt.vsg");
        auto song=std::make_unique<Session>();
        if(reopen){
            expect(loadSession(file,*song),"Load session in new process");
            expect(song->song.notes[2].hit.role==Fifth && song->song.notes[5].hit.role==Root,"Same-pitch G4 identities survived");
            expect(wav(dir.getChildFile("Reopen.wav"),*song),"Bounce recalled session");
            expect(dir.getChildFile("Reopen.wav").hasIdenticalContentTo(dir.getChildFile("Felt.wav")),"Identical 24-bit stereo render");
        }else{
            auto sounds=factory();song->sound=sounds[0];song->song=example();
            expect(saveSession(file,*song),"Persist patch, sample data and performance");
            expect(wav(dir.getChildFile("Felt.wav"),*song),"Bounce the listening phrase");
            auto midi=dir.getChildFile("Written.mid");expect(exportMidi(midi,*song),"Write standard MIDI");
            j::MidiFile read;auto input=midi.createInputStream();expect(input && read.readFrom(*input) && read.getNumTracks()==1,"Read back MIDI");
            int keys=0,firstG=0,secondG=0;
            auto* track=read.getTrack(0);
            for(int i=0;i<track->getNumEvents();++i){
                auto& ev=track->getEventPointer(i)->message;
                if(!ev.isNoteOn())continue;++keys;
                if(ev.getNoteNumber()==67){if(!firstG)firstG=ev.getChannel();else if(!secondG)secondG=ev.getChannel();}
            }
            expect(keys==30 && firstG && secondG && firstG!=secondG,"Separate simultaneous G4 MIDI channels");
            auto bad=dir.getChildFile("Bad.vsg");bad.replaceWithText("Invalid");
            expect(!loadSession(bad,*song) && song->sound.name=="Felt and Glass","Reject corrupt session without replacing current work");
            Engine engine;engine.prepare(48000);
            auto& sound=song->sound;auto& p=sound.patch;
            auto play=[&](int framesToPlay){
                double squares=0.;
                for(int i=0;i<framesToPlay;++i){
                    auto x=engine.sample(sound);
                    check(std::isfinite(x.l)&&std::isfinite(x.r)&&std::max(std::abs(x.l),std::abs(x.r))<=.9501);
                    squares+=x.l*x.l+x.r*x.r;
                }
                return std::sqrt(squares/(2*framesToPlay));
            };
            auto a=chord(0,2,1,1),b=chord(1,2,4,4);
            auto tone=[&](Hit h){
                engine.panic();engine.configure(p);engine.down(sound,h);
                std::vector<float> v(8192);for(float& x:v)x=engine.sample(sound).l;return v;
            };
            expect(a.key==67 && a.velocity==b.velocity && a.rank==b.rank && tone(a)!=tone(b),"Role changes G4 timbre");
            p.roles=0;expect(tone(a)==tone(b),"Role bypass yields identical output");
            p.roles=1;p.transpose=4;auto transposed=tone(a);p.transpose=0;auto ref=a;ref.key+=4;
            expect(tone(ref)==transposed && a.key==67,"+4 matches B4 without editing written G4");
            for(bool reverse:{false,true}){
                engine.panic();engine.down(sound,a);play(6000);engine.down(sound,b);play(4000);
                auto first=reverse?b:a,last=reverse?a:b;engine.up(first.id);play(26000);
                expect(!engine.find(first.id) && engine.find(last.id) && engine.find(last.id)->keyDown,"Independent G4 release");
                engine.pedal(true);engine.up(last.id);play(25000);expect(engine.find(last.id)!=nullptr,"Sustain");
                engine.pedal(false);play(25000);expect(engine.active()==0,"Clear pedal");
            }
            for(auto& s:sounds){
                sound=s;engine.panic();engine.configure(p);engine.down(sound,a);engine.down(sound,b);
                double value=play(24000);
                expect(value>.0001 && saveSession(dir.getChildFile("Roundtrip.vsg"),*song),"Sound "+j::String(s.name)+" RMS "+j::String(value,5));
            }
            std::vector<std::vector<float>> audio;
            for(int i=0;i<8;++i){
                p.slot[0].kind=i;auto v=tone(a);bool distinct=std::find(audio.begin(),audio.end(),v)==audio.end();
                audio.push_back(v);expect(distinct && play(12000)>.00001,"Distinct audible source "+j::String(i+1));
            }
            p.slot[0].frequencyMod=1;
            expect(tone(a)!=audio.back() && play(12000)>.00001,"FM differs from phase modulation");
            p=Patch{};p.poly=2;engine.panic();engine.configure(p);
            engine.down(sound,a);play(3000);engine.down(sound,b);play(4000);engine.up(b.id);play(500);
            engine.down(sound,ref);expect(engine.steals==1 && !engine.find(b.id),"Steal released note first");
            p.poly=128;p.slot[0].unison=16;engine.configure(p);
            expect(engine.budget()<16 && p.slot[0].unison==16,"Voice budget leaves requested settings intact");
        }
        ok=true;
    }catch(const std::exception& e){log+=j::String(e.what())+"\n";}
    dir.getChildFile(reopen?"recall.txt":"check.txt").replaceWithText(log);return ok;
}
}
