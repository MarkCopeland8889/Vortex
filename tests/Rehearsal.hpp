#pragma once
#include "../src/Studio.hpp"
namespace va {
inline int rehearse(File dir,bool restart){
 dir.createDirectory();auto f=dir.getChildFile("Rehearsal.vtxsong");
 auto log=dir.getChildFile(restart?"reopened.txt":"rehearsal.txt");
 log.replaceWithText("Vortex 0.4 / 16 bars, generated audio fixtures / 48 kHz\n");
 try{
  auto test=[&](bool pass,String what){require(pass,what);log.appendText("PASS "+what+"\n");};
  auto app=make_unique<Studio>(true);auto& u=*app;auto& e=u.engine;
  Buffer output(2,1024);
  auto process=[&](int total){
   while(total>0){int size=std::min(997,total);e.process(nullptr,0,output.getArrayOfWritePointers(),2,size);e.collect();total-=size;}
  };
  if(!restart){
   Song s;s.limit=false;s.bpm=120;s.loopA=16;s.loopB=32;s.fixedCycle=true;s.pitchShift=4;
   auto sample=make_shared<Audio>();sample->b.setSize(2,48000);
   for(int i=0;i<48000;++i){
    float value=.125f*std::sin(float(tau*220*i/48000.))*std::exp(-i/24000.f);
    for(int ch=0;ch<2;++ch)sample->b.setSample(ch,i,value);
   }
   sample->index();
   int synth=s.add(keys).id;
   auto& keyboard=s.add(sampler);keyboard.sample=sample;keyboard.root=60;
   auto& line=s.region(keyboard,0,64,"Pitched");for(int m=0;m<16;++m)s.note(line,60+m%4,4*m,1.5);
   auto& pads=s.add(kit);pads.factory=false;pads.pads[0]=sample;pads.padNames[0]="Strike";
   int kitId=pads.id;
   auto& beat=s.region(pads,0,64,"Percussion");for(int i=0;i<64;++i)s.note(beat,36,i,.25);
   auto& vocal=s.add(wave,"Audio fixture");int audio=vocal.id;
   s.region(vocal,8,2,"Reference tone").audio=sample;
   int parent=s.add(group).id;
   auto& gen=s.generator;gen.advanced=true;gen.keys[60]={{1},{1,0,0,true,{60,64,71}}};gen.strum=16;gen.strokes={{1,2,3},{3,2,1}};
   u.activate(s);e.loop=false;process(1);u.record();process(96000);
   for(int bar=0;bar<16;++bar){
    u.press(60);process(1200);u.shiftSustain(true);u.release(60);process(44700);u.shiftSustain(false);process(50100);
   }
   u.playStop();process(64);u.timerCallback();process(64);
   test(u.region()&&u.region()->notes.size()==48&&u.region()->len==64,"Recorded 16 bars and 48 strummed notes");
   u.edit("Finish rehearsal",[&](Song& s){
    auto& p=s.track(kitId)->padState[0];p.hi=.25;p.reverse=true;p.volume=-3;p.envelope=true;p.curves[0].points={{0,.32f,.6f},{1,0}};
    auto& t=*s.track(synth);int fx=s.next++;t.inserts.push_back({"PurestGain","",false,fx});
    t.lanes.get("fx."+String(fx)+".0","Gain").points={{0,.35f,.4f},{32,.5f,-.4f},{64,.3f}};
    Studio::regroup(s,{audio,kitId},parent,0);
   });
   u.doc.save(f);test(f.existsAsFile(),"Saved recording with routing, automation and sample references");
   e.loop=true;e.go(16);e.send({Action::play});process(16*24000+17);
   test(e.now==16*24000+17,"Loop bounds are sample aligned");
  }else{
   u.activate(SessionIO::read(f),f);
   auto& s=u.song;auto& t=s.tracks[0];
   test(t.clips.front().notes.size()==48&&s.pitchShift==4&&s.generator.keys.at(60).size()==2,"Restored editable take and variations in fresh process");
   test(s.tracks.size()==5&&t.lanes.lanes[0].points[0].bend==.4f&&s.tracks[3].parent==s.tracks[2].id,"Reopened group and effect curve");
  }
  auto& s=u.song;
  auto path=[&](String name){return dir.getChildFile((restart?"after-":"before-")+name);};
  auto r=make_unique<Renderer>(s,48000,u.catalog,true);
  bounce(*r,path("mix.wav"),64,0,nullptr,nullptr,32);
  auto mix=readSound(path("mix.wav"));test(mix->b.getNumSamples()==1536000&&mix->b.getMagnitude(0,1536000)>.01f,"Stereo mix length and peak");
  vector<std::pair<Id,File>> files;for(auto& t:s.tracks)if(!t.parent)files.emplace_back(t.id,path("stem"+String(t.id)+".wav"));
  std::atomic<bool> abort{false};std::atomic<float> progress{0};
  r=make_unique<Renderer>(s,48000,u.catalog,true);renderStems(*r,files,0,64,0,abort,progress);
  Buffer sum(2,1536000);sum.clear();for(auto& [id,file]:files){
   auto stem=readSound(file);test(stem->b.getNumSamples()==1536000&&stem->b.getMagnitude(0,1536000)>.001f,"Audible stem "+String(id));
   for(int c=0;c<2;++c)sum.addFrom(c,0,stem->b,c,0,1536000);
  }
  for(int c=0;c<2;++c)sum.addFrom(c,0,mix->b,c,0,1536000,-1.f);
  test(sum.getMagnitude(0,1536000)<.00001f,"Top-level stems sum to the decoded master");
  writeMidi(s,path("take.mid"));MidiFile midi;FileInputStream stream(path("take.mid"));test(midi.readFrom(stream,false)&&midi.getNumTracks()==4,"Decoded MIDI has three musical tracks and a tempo map");
  int count=0;
  for(auto* event:*midi.getTrack(1))if(event->message.isNoteOn()){
   auto& n=s.tracks[0].clips.front().notes.at(count++);
   require(event->message.getNoteNumber()==n.pitch+4&&std::abs(n.at*960-event->message.getTimeStamp())<=1,"Unexpected transposed MIDI event");
  }
  test(count==48,"All written events shifted once, within one tick");
  if(restart){
   auto compare=[&](String name){
    auto original=dir.getChildFile("before-"+name);
    require(original.existsAsFile(),"Missing pre-restart export");
    if(name.endsWith(".mid")){test(SHA256(path(name))==SHA256(original),"Identical MIDI after restart");return;}
    auto a=readSound(original),b=readSound(path(name));require(a->b.getNumSamples()==b->b.getNumSamples(),"Length changed after restart");
    int n=a->b.getNumSamples();for(int c=0;c<2;++c)a->b.addFrom(c,0,b->b,c,0,n,-1.f);
    auto peak=a->b.getMagnitude(0,n);test(peak<.00001f,"Restart difference "+name+"   "+String(peak,9));
   };
   compare("mix.wav");compare("take.mid");for(auto& [id,file]:files)compare("stem"+String(id)+".wav");
   u.timingEdit("Edit reopened take",[](Song& s){s.tracks.front().clips.front().notes[0].pitch++;});
   u.doc.save(dir.getChildFile("Editable.vtxsong"));
   test(SessionIO::read(dir.getChildFile("Editable.vtxsong")).tracks[0].clips[0].notes.front().pitch==61,"Edit and resave reopened take");
   auto examples=File::getSpecialLocation(File::currentExecutableFile).getSiblingFile("Examples");
   if(examples.isDirectory())for(String name:{"Violet Hours","Surge","Library"}){
    auto song=SessionIO::read(examples.getChildFile(name+".vtxsong"));u.activate(song);process(128);e.loop=false;e.send({Action::play});process(4800);
    test(!u.missingPlugins()&&e.running,"Opened packaged example   "+name);
   }
  }
  log.appendText("Rehearsal passed\n");return 0;
 }catch(const std::exception& x){log.appendText("FAIL "+String(x.what())+"\n");return 1;}
}
}
