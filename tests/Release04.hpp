#pragma once
#include "../src/Studio.hpp"
namespace va {
inline int verify04(File dir){
 dir.createDirectory();auto log=dir.getChildFile("release04.txt");log.replaceWithText("Vortex 0.4 / generated input, simulated callbacks at 48 kHz\n");
 int checks=0;
 try{
  auto app=make_unique<Studio>(true);auto& u=*app;auto& e=u.engine;
  auto check=[&](bool ok,String name){require(ok,name);++checks;log.appendText("PASS "+name+"\n");};
  Song s;s.bpm=120;s.limit=false;int id=s.add(keys).id;s.pitchShift=4;s.generator.voicing=1;
  Buffer output(2,1024);
  auto render=[&](int total){
   float peak=0;while(total){int n=std::min(total,480);e.process(nullptr,0,output.getArrayOfWritePointers(),2,n);e.collect();peak=std::max(peak,output.getMagnitude(0,n));total-=n;}
   return peak;
  };
  auto start=[&]{u.activate(s);render(32);u.playStop();render(32);u.record();render(16);};
  auto stop=[&]{u.playStop();render(32);u.timerCallback();render(32);};
  auto attacks=[&]{vector<int> v;for(auto& event:e.take.events)if(event.vel>0)v.push_back(event.key);return v;};
  for(int first:{60,67}){
   start();u.press(60);render(1200);u.press(67);render(800);
   check(e.soundingCount[71]==2&&attacks()==Order{60,64,67,67,71,74},"Both written G4 attacks sound B4");
   u.release(first);check(render(800)>0&&e.soundingCount[71]==1,"Other owner retains B4 after release of "+String(first));
   u.release(127-first);render(64);check(!e.lit[71],"Final release ends shared pitch");stop();
   auto* part=u.region();check(part&&part->notes.size()==6&&std::count_if(part->notes.begin(),part->notes.end(),[](auto& n){return n.pitch==67;})==2,"Take retains both editable notes");
   auto file=dir.getChildFile("Overlap.vtxsong");SessionIO::write(file,u.song);
   auto song=SessionIO::read(file);auto r=make_unique<Renderer>(song,48000,u.catalog,true);
   auto& events=r->strip(id)->events;
   check(song.pitchShift==4&&std::count_if(events.begin(),events.end(),[](auto& ev){return ev.key==71&&ev.vel>0;})==2,"Reopened score shifts both G4 events exactly once");
  }
  auto& gen=s.generator;gen.voicing=3;gen.strum=16;s.pitchShift=0;
  for(int bpm:{120,60})for(bool reverse:{false,true}){
   gen.reverse=reverse;s.bpm=bpm;start();u.press(60);render(480);u.shiftSustain(true);u.release(60);render(40000);
   int step=720000/bpm;
   auto& v=e.take.events;
   check(v.size()==4&&v[1].time-v[0].time==step&&v[2].time-v[0].time==step*2&&v[3].time-v[0].time==step*3&&v[0].key==(reverse?71:60),"Shift finishes "+String(reverse?"descending":"ascending")+" sweep at "+String(bpm)+" BPM");
   u.shiftSustain(false);render(1);check(v.size()==8,"Pedal up releases all four notes");stop();
  }
  s.bpm=120;gen.reverse=false;gen.strum=256;start();u.press(60);render(1499);
  check(e.take.events.size()==4&&e.take.events[3].time-e.take.events[0].time==1125,"1/256 crosses 480-frame callbacks and irregular ends");stop();
  gen.strum=0;gen.advanced=true;gen.voicing=0;
  gen.keys[60]={{1},{1,0,0,true,{52,56}}};gen.keys[62]={{1},{1,0,0,true,{51,81}}};
  start();u.press(60);render(500);u.release(60);render(10);u.press(60);u.press(62);render(300);
  check(e.lit[52]&&e.lit[56]&&e.lit[62]&&!e.lit[51],"C T2 and D T1 advance independently");
  u.releaseKeys();render(4);u.press(62);render(300);check(e.lit[51]&&e.lit[81],"D remembers T2");stop();
  gen.advanced=false;gen.arp=16;gen.mode=1;gen.lines={{{1},{2}}};start();
  for(auto chord:vector<Order>{{60,64,67},{60,65,69},{60,64,67}}){
   for(int k:chord)u.press(k);render(6500);u.releaseKeys();render(128);
  }
  auto played=attacks();
  check(played.size()>=3&&played.back()==64&&played[0]==60&&played[1]==60,"Exact manual chord combinations remember separate Arp Times");stop();
  gen.mode=2;gen.voicing=1;gen.lines={{{1},{2}},{{2}},{{3}}};start();
  for(int expect:{60,64,67,60}){
   u.press(60);render(6000);auto a=attacks();check(!a.empty()&&a.back()==expect,"Arp timeline first step "+String(expect));
   u.shiftSustain(true);u.release(60);render(6500);check(a==attacks(),"Sustained release stops new Arp attacks");
   u.shiftSustain(false);render(10);
  }
  e.send({Action::resetTimes,0,2});u.press(60);render(6000);check(attacks().back()==60,"Reset all Arp positions to Timeline 1 T1");stop();
  Take take;take.prepare(id,false,48000);take.grid=.25;take.used=16000;
  for(int i=0;i<3;++i){take.events.push_back({864+1200*i,60+i,.6f,i+1,0,1});take.events.push_back({1344+1200*i,60+i,0,i+1,0,1});}
  take.put(s);auto& points=s.tracks.front().clips.back().notes;
  check(points.size()==3&&std::abs(points[0].at)<1e-8&&std::abs(points[1].at-.05)<1e-8&&std::abs(points[2].at-.1)<1e-8&&std::abs(points[2].len-.02)<1e-8,"Record quantize shifts 18/43/68 ms to 0/25/50 ms");
  log.appendText(String(checks)+" passed\n");return 0;
 }catch(const std::exception& ex){log.appendText("FAIL "+String(ex.what())+"\n");return 1;}
}
}
