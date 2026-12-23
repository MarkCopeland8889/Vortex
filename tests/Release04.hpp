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
  {
   Song set;set.pitchShift=4;set.bpm=120;set.limit=false;
   auto audio=make_shared<Audio>();audio->b.setSize(2,48000);
   for(int i=0;i<48000;++i)for(int ch=0;ch<2;++ch)audio->b.setSample(ch,i,.12f+.05f*std::sin(float(i)*.1f));
   audio->index();
   auto& kitTrack=set.add(kit);int kid=kitTrack.id;kitTrack.factory=false;kitTrack.padSide=6;
   auto& clip=set.region(kitTrack,0,4,"Pad notes");
   for(int i=0;i<36;++i){kitTrack.pads[i]=audio;kitTrack.padNames[i]="Tone";set.note(clip,36+i,i*.1,.1);}
   int aid=set.add(wave).id;auto& key=set.add(sampler);key.sample=audio;key.root=60;
   int keyId=key.id;set.note(set.region(key,0,4,"Pitched"),60,0,1);
   int folder=set.add(group).id;
   u.activate(set);u.dock=Studio::instrument;render(1);
   for(int n:{6,4,5,6}){
    u.changeGrid(n);render(100);auto& ev=e.live->strip(kid)->events;
    check(ev.size()==size_t(n*n*2)&&ev.front().key==36&&e.live->strip(keyId)->events.front().key==64,"Grid "+String(n)+"x"+String(n)+" hides inactive MIDI slots and excludes pad transpose");
    auto map=padKeys(n);std::set<int> keys;
    for(int i=0;i<map.length();++i)keys.insert(u.inputKey(map[i]));
    check(keys.size()==n*n&&*keys.begin()==36&&*keys.rbegin()==35+n*n,"Every visible shortcut selects exactly one pad");
   }
   for(int mode:{0,1,2}){
    auto t=*u.tr();t.padState[0].mode=mode;Voice v;v.start(t,{0,36,1.f,1},48000);
    int frames=0;while(v.alive&&frames<125000){
     if(frames==(mode==1?120000:12000))v.off(0,48000);
     if(!v.alive)break;
     float l=0,r=0;v.renderPad(t,48000,l,r);require(l>0&&l==r,"Stereo pad signal lost");++frames;
    }
    check(frames==(mode==0?48000:mode==1?120000:12000),"Pad mode "+String(mode)+" stops at frame "+String(frames));
   }
   PadSettings p;p.lo=.25;p.hi=.75;p.pitch=12;p.reverse=true;p.envelope=true;p.volume=-6;p.pan=-.2f;
   p.curves[0].points={{0,.1f,.6f},{.55,.8f,-.6f},{1,.3f}};p.curves[1].points={{0,.5f},{1,1}};
   p.curves[2].points={{0,.1f},{1,.2f}};p.curves[3].points={{0,0},{1,1}};
   u.assignPad(kid,0,{audio,"Trimmed",p});u.padCommand(2);u.padIndex=1;u.padCommand(5);
   u.padCommand(1);check(!u.tr()->pads[1]&&u.tr()->pads[0]==audio,"Per-pad cut retains shared source");u.undo(false);
   u.placePad(kid,0,aid,0,false);u.placePad(kid,0,aid,1,true);
   auto& regions=u.song.track(aid)->clips;
   check(regions[0].audio->b.getNumSamples()==12000&&regions[1].audio==audio&&regions[0].audio->b.getMagnitude(0,12000)>.001f,"Edited pad drag bakes one sweep and Alt keeps full original");
   auto sound=regions[0].audio;
   Voice v;v.start(*u.tr(),{0,36,1,1},48000);bool identical=true;
   for(int i=0;i<12000;++i){float l=0,r=0;v.renderPad(*u.tr(),48000,l,r);identical&=l==sound->b.getSample(0,i)&&r==sound->b.getSample(1,i);}
   check(identical,"Rendered stereo matches the live voice sample for sample");
   u.presetRoot=dir.getChildFile("Presets");u.savePreset(4,"Pitched pad");
   auto pFile=u.presetRoot.getChildFile(u.song.saved[0]->uid+".vtxpreset");
   auto f=dir.getChildFile("PadKit.vtxsong");SessionIO::write(f,u.song);auto re=SessionIO::read(f);
   check(re.saved.size()==1&&re.saved[0]->tracks[0].padState[0].curves[0].points[0].bend==.6f,"Project preset and per-segment shape survived reload");
   u.activate(set);u.recall(SessionIO::read(pFile));check(u.song.saved.empty()&&u.tr()->padState[0].reverse,"Second song recalls global pad without importing project list");
   u.edit("Group",[&](Song& song){Studio::regroup(song,{kid,aid},folder,0);});render(32);
   check(u.trackNumber(kid)=="2.1"&&u.trackNumber(aid)=="2.2","Drop and decimal sibling order");
   u.edit("Reorder",[&](Song& song){Studio::regroup(song,{aid},folder,0);});render(32);
   check(u.trackNumber(aid)=="2.1"&&u.trackNumber(kid)=="2.2","Reorder within group");u.undo(false);render(32);
   check(u.trackNumber(kid)=="2.1","Restore group order on undo");
   u.select(keyId);u.dock=Studio::effects;
   u.edit("Automate effect",[&](Song& s){
    auto& t=*s.track(keyId);int effect=s.next++;
    t.inserts.push_back({"PurestGain","",false,effect});
    auto& lane=t.lanes.get("fx."+String(effect)+".0","Gain");lane.enabled=false;lane.points={{0,.2f,.85f},{4,.8f}};
    t.lanes.get("pan","Pan").points={{0,0},{4,1}};
   });
   u.insertAction(2,2);u.insertAction(2,0);u.insertAction(5);
   auto& t=*u.tr();check(t.lanes.lanes.size()==3&&t.inserts.size()==2&&t.lanes.lanes.back().points[0].bend==.85f&&!t.lanes.lanes.back().enabled&&t.lanes.lanes.back().target=="fx."+String(t.inserts[1].id)+".0","Copy includes only selected insert's independent automation and Cancel protects clipboard");
   u.insertAction(3,1);check(u.tr()->inserts.size()==3&&u.tr()->lanes.lanes.size()==3,"Settings-only duplicate excludes lanes");
   u.fxIndex=1;u.insertAction(1);u.select(aid);u.insertAction(5);
   check(u.tr()->inserts.size()==1&&u.tr()->lanes.lanes.size()==1&&u.song.track(keyId)->inserts.size()==2,"Cut moves matching lanes atomically");
   u.undo(false);check(u.tr()->inserts.empty()&&u.song.track(keyId)->inserts.size()==3,"Undo restores moved insert");
   u.select(keyId);u.activeCurve={keyId,-1,0,"pan","Pan"};u.pickedPoints={0,4};u.pointAction(2);u.pointAction(4);
   check(u.tr()->lanes.find("pan")->points.empty(),"Backspace removes only selected points");u.pointAction(5);
   check(u.tr()->lanes.find("pan")->points.size()==2,"Paste restores relative times");
   u.activate(set);u.dock=Studio::piano;u.keyPressed(KeyPress(KeyPress::F2Key,{},0));
   check(u.typing&&u.editTool,"F2 toggles tools while typing remains on");
   u.song.generator=gen;u.savePreset(2,"Arp timelines");auto global=u.presetRoot.getChildFile(u.song.saved.back()->uid+".vtxpreset");
   u.activate(set);u.recall(SessionIO::read(global));check(u.song.generator.lines==gen.lines&&u.song.generator.mode==2,"All timelines survive global preset recall");
  }
#if JUCE_DEBUG
  // Inspect the scheduler between audio calls. No extra checks on the real-time path.
  {
   auto fresh=[&]{s=Song{};s.bpm=120;s.limit=false;id=s.add(keys).id;};
   auto releaseAll=[&]{u.releaseKeys();render(64);};
   auto events=[&]{vector<Frame> t;for(auto& ev:e.take.events)if(ev.vel>0)t.push_back(ev.time);return t;};
   for(int mode:{0,1}){
    fresh();gen.voicing=3;gen.arp=16;gen.mode=mode;gen.lines={{{1},{2},{3},{4}}};
    start();u.press(60);u.press(60);render(24500);
    check(attacks()==(mode?Order{60,60,60,60,60}:Order{60,64,67,71,60}),mode?"Per press holds T1 and ignores repeat":"Per run makes five passes including wrap");
    releaseAll();u.press(60);render(480);
    check(attacks().back()==(mode?64:60),"Re-press starts with the intended Arp order");stop();
   }
   for(int delay:{240,720,1200}){
    fresh();gen.strum=16;start();u.press(67);render(delay);
    u.press(60);render(6800);auto times=events();
    check(times.size()==2&&times[0]==976&&times[1]-times[0]==(delay<960?6000:delay)
          &&attacks()==(delay<960?Order{60,67}:Order{67,60}),"20 ms manual grouping with "+String(delay/48)+" ms between keys");stop();
   }
   fresh();gen.voicing=3;gen.strum=16;gen.strokes={{3,1,2,4}};gen.strumSwing=.25f;gen.focus=1;
   start();u.press(60);render(20000);auto times=events();
   check(attacks()==Order{67,60,64,71}&&times[1]-times[0]==7500&&times[2]-times[1]==4500&&times[3]-times[2]==7500
      &&e.take.events[1].vel>e.take.events[0].vel,"Custom Strum order, swing and focus by chord position");stop();
   start();u.press(60);render(500);u.release(60);render(20000);
   check(attacks()==Order{67}&&e.take.events.size()==2,"Lifting without sustain cancels unsounded notes");stop();
   start();u.press(60);render(500);e.send({Action::pedal,0,0,1.f});u.release(60);render(20000);
   check(attacks()==Order{67,60,64,71}&&e.lit[71],"CC64 completes the pending strum");
   e.send({Action::pedal});render(16);check(!e.lit[71]&&e.take.events.size()==8,"CC64 up releases the four owners");stop();
   fresh();gen.advanced=true;gen.keys[60]={{1},{1,0,0,true,{61,65}}};
   start();u.press(60);render(40);releaseAll();u.song.generator.advanced=false;u.syncPlay();u.press(60);render(40);releaseAll();
   u.song.generator.advanced=true;u.syncPlay();u.press(60);render(40);
   check(attacks()==Order{60,64,67,60,61,65},"Turning off Chords pauses the assigned key then resumes at T2");stop();
   fresh();start();
   for(int mask:{1,2,4,7}){
    for(auto& p:e.progress){p.chord=1;p.arp=2;p.stroke=3;p.line=4;}
    e.send({Action::resetTimes,0,mask});render(10);
    check(std::all_of(e.progress.begin(),e.progress.end(),[&](auto& p){
     return p.chord==(mask&1?0:1)&&p.arp==(mask&2?0:2)&&p.stroke==(mask&4?0:3)&&p.line==(mask&2?0:4);
    }),"Reset mask "+String(mask)+" changes all and only selected positions");
   }
   stop();
   fresh();s.pitchShift=6;start();u.press(121);u.press(122);render(128);
   check(e.lit[127]&&attacks()==Order{121},"Top MIDI pitch does not wrap out-of-range attacks");
   u.setTranspose(-6);u.release(121);u.release(122);render(128);
   check(!e.lit[127]&&e.take.events.size()==2&&e.take.events[1].key==121,"Mid-note transpose releases the original sounding pitch");stop();
  }
#endif
  log.appendText(String(checks)+" passed\n");return 0;
 }catch(const std::exception& ex){log.appendText("FAIL "+String(ex.what())+"\n");return 1;}
}
}
