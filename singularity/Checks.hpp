#pragma once
#include "Session.hpp"
#include "TableTools.hpp"
#include "Performance.hpp"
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
            Wave original;generate(original,4,53471);original.phase[4][7]=.19f;
            auto generated=std::make_unique<Atlas>(original);
            auto tableFile=dir.getChildFile("Table.wav");
            expect(exportTable(tableFile,*generated),"Export eight wavetable frames");Wave back;
            expect(importTable(tableFile,back),"Import the harmonic table");auto result=std::make_unique<Atlas>(back);
            float error=0;for(int i=0;i<frames;++i)for(int k=0;k<cycle;++k)
                error=std::max(error,std::abs(result->data[i][5][k]-generated->data[i][5][k]));
            expect(error<.0002f,"Table reconstruction peak difference "+j::String(error,7));
            expect(!importTable(dir.getChildFile("Felt.wav"),back),"Decline ambiguous stereo music as a wavetable");
            float offset=0;
            for(int i=0;i<4096;++i)offset+=analogue(5,i/4096.f,1.f/4096.f,.3f);
            expect(std::abs(offset/4096)<.0001f,"Asymmetric pulse has zero mean");
            auto study=std::make_unique<Session>(*song);auto& s=study->sound;
            expect(!morph(s,.5f,.5f),"Empty morph refused");
            for(int i=0;i<4;++i){
                s.patch.slot[0].level=i/4.f;s.patch.bus[0].cutoff=500.f*(i+1);captureScene(s,i);
            }
            check(morph(s,0,0));check(s.patch.slot[0].level==0);
            check(morph(s,1,1));check(s.patch.slot[0].level==.75f);
            s.locks=1;check(morph(s,.5f,.5f));
            expect(s.patch.slot[0].level==.75f && s.patch.bus[0].cutoff==1250.f,"Morph corners and source lock");
            s.pattern.repeats=2;s.pattern.swing=.25f;study->song=printPattern(s.pattern,120);
            expect(study->song.count==64 && study->song.notes[1].start==15000 && study->song.notes[32].hit.pass==1 &&
                study->song.notes[32].hit.role==Fifth,"Swing timing and rotating Times order");
            s.pattern.order=2;
            auto printed=dir.getChildFile("Arpeggio.vsg");
            expect(saveSession(printed,*study) && loadSession(printed,*study) && study->song.notes[0].hit.role==Root &&
                s.pattern.order==2 && s.defined==15 && s.locks==1,"Recall edited pattern independently of notes and locked corners");
            s.pattern.repeats=16;s.pattern.division=32;auto full=printPattern(s.pattern,240);
            expect(full.count==maxNotes && full.notes.back().hit.pass==15,"Bounded 16-pass arpeggio");
            auto bad=dir.getChildFile("Bad.vsg");bad.replaceWithText("Invalid");
            expect(!loadSession(bad,*song) && song->sound.name=="Felt and Glass","Reject corrupt session without replacing current work");
            j::MemoryBlock payload;check(file.loadFileAsData(payload));
            auto* raw=static_cast<char*>(payload.getData());raw[payload.getSize()-1]^=1;
            check(bad.replaceWithData(payload.getData(),payload.getSize()));
            expect(!loadSession(bad,*song) && song->song.count==30,"Reject damaged end marker without replacing take");
            check(bad.replaceWithData(payload.getData(),payload.getSize()/2));
            expect(!loadSession(bad,*song) && song->sound.name=="Felt and Glass","Reject truncated embedded recording without replacing patch");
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
            for(int index=0;index<4;++index){
                bool all=true;
                for(int kind=0;kind<8;++kind){
                    p=Patch{};p.fx.bypass=1;p.slot[0].level=0;p.slot[index].kind=kind;p.slot[index].level=.64f;
                    engine.panic();engine.configure(p);engine.down(sound,a);
                    all&=play(16000)>.00001 && engine.samples==16000;
                }
                expect(all,"All eight methods audible in slot "+j::String(index+1));
            }
            p=Patch{};engine.panic();engine.configure(p);engine.down(sound,a);
            for(int i=0;i<8;++i){
                for(int j=0;j<4;++j){p.slot[j].kind=(i+j)%8;p.slot[j].level=.33f;p.slot[j].bus=j;}
                p.bus[i%4].resonance=1;p.fx.feedback=.94f;p.fx.size=.98f;
                engine.configure(p);check(play(8192)>.00001 && engine.find(a.id));
            }
            expect(engine.samples==65536,"Held note through eight four-engine configurations and maximum feedback");
            auto renderByBlock=[&](int size){
                Engine reader;reader.prepare(48000);reader.configure(p);Player sequence;sequence.start(48000);
                std::vector<float> output(96000);int pos=0;
                while(pos<int(output.size())){
                    reader.configure(p);
                    for(int j=0;j<size && pos<int(output.size());++j){
                        sequence.tick(reader,sound,song->song);
                        output[pos++]=reader.sample(sound).l;
                    }
                }
                return output;
            };
            expect(renderByBlock(32)==renderByBlock(480),"32 and 480 frame partitions produce identical left samples");
            p=Patch{};p.poly=2;engine.panic();engine.configure(p);
            engine.down(sound,a);play(3000);engine.down(sound,b);play(4000);engine.up(b.id);play(500);
            ref.id=7;engine.down(sound,ref);expect(engine.steals==1 && !engine.find(b.id),"Steal released note first");
            p.poly=128;p.slot[0].unison=16;engine.configure(p);
            expect(engine.budget()<16 && p.slot[0].unison==16,"Voice budget leaves requested settings intact");
        }
        ok=true;
    }catch(const std::exception& e){log+=j::String(e.what())+"\n";}
    dir.getChildFile(reopen?"recall.txt":"check.txt").replaceWithText(log);return ok;
}
}
