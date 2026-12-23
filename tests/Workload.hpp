#pragma once
#include "../src/Studio.hpp"
namespace va {
// No speaker or microphone access. The timed run uses the same process() and
// controller code as the GUI and pumps messages for an offscreen VST3 editor.
inline int workload(File dir,int seconds){
 dir.createDirectory();auto report=dir.getChildFile(seconds?"endurance.txt":"timing.txt");
 report.replaceWithText("Vortex 0.4 / offline callbacks and generated media\n");
 auto say=[&](String m){report.appendText(m+"\n");};
 try{
  auto owner=make_unique<Studio>(true);auto& u=*owner;auto& e=u.engine;
  auto now=[](){return Time::getMillisecondCounterHiRes();};
  auto audio=make_shared<Audio>();audio->b.setSize(2,48000);
  for(int i=0;i<48000;++i)for(int c=0;c<2;++c)audio->b.setSample(c,i,float(.08*std::sin(tau*110*i/48000)));
  audio->index();
  Buffer out(2,1024);
  auto run=[&](int n){
   e.process(nullptr,0,out.getArrayOfWritePointers(),2,n);e.collect();
   float level=out.getMagnitude(0,n);require(std::isfinite(level),"Non-finite level");return level;
  };
  if(!seconds){
   for(int count:{1024,16384,65536}){
    Song s;auto& t=s.add(keys);int id=t.id;auto& c=s.region(t,0,count/16.,"MIDI");
    for(int i=0;i<count;++i)s.note(c,48+i%24,i/16.,.05);
    int fx=s.next++;t.inserts.push_back({"PurestGain","",false,fx});
    auto& track=s.add(wave);int waveId=track.id;s.region(track,0,1,"Audio").audio=audio;
    u.activate(s);run(128);std::array<vector<double>,4> costs;
    for(int i=0;i<7;++i){
     auto a=now();u.timingEdit("Move note",[&](Song& s){s.track(id)->clips[0].notes[0].pitch=60+(i&1);});
     auto b=now();u.timingEdit("Move audio",[&](Song& s){s.track(waveId)->clips[0].at=.1*i;},{waveId});
     auto c=now();u.writeFX(id,fx,0,i%2?.3f:.6f,true);
     auto d=now();u.scheduleDirty();auto f=now();run(256);
     int k=0;for(double ms:{b-a,c-b,d-c,f-d})costs[k++].push_back(ms);
    }
    String msg=String(count)+" notes, median / worst ms";
    int i=0;for(auto& a:costs){std::sort(a.begin(),a.end());msg+="   "+StringArray{"note","audio","FX","Play"}[i++]+" "+String(a[3],3)+" / "+String(a.back(),3);}
    say(msg);
   }
   for(int rate:{44100,48000,96000})for(int blockSize:{64,128,256,480,512,1024,373}){
    Song s;s.limit=false;s.bpm=120;
    auto& t=s.add(wave);auto impulse=make_shared<Audio>();impulse->rate=rate;impulse->b.setSize(2,rate);impulse->b.clear();
    impulse->b.setSample(0,0,.5f);impulse->index();s.region(t,.25,1,"Impulse").audio=impulse;
    e.hz=rate;u.activate(s);run(1);e.loop=false;e.send({Action::play});
    int first=-1,total=0;
    while(total<rate){
     int n=std::min(rate-total,blockSize);run(n);for(int i=0;i<n;++i)if(std::abs(out.getSample(0,i))>.1f&&first<0)first=total+i;
     total+=n;
    }
    require(std::abs(first-s.frame(.25,rate))<=1,"Impulse moved at "+String(rate)+" Hz");
   }
   say("PASS 21 sample rate and block size pairs, impulse within one sample");
   e.hz=48000;
   Song s;s.limit=false;s.bpm=120;s.loopA=16;s.loopB=32;s.fixedCycle=true;
   auto& t=s.add(keys);s.note(s.region(t,16,16,"Loop"),60,0,.5);
   u.activate(s);run(16);e.loop=true;e.go(16);e.send({Action::play});
   for(int lap=0;lap<100;++lap){
    int length=384000+(lap?0:1);
    for(int i=0;i<length;i+=1024){int n=std::min(1024,length-i);float peak=run(n);if(i==0)require(peak>.001,"Missing attack on repeat");}
    require(e.now==384001,"Loop drift");
   }
   say("PASS 100 cycles from bar 5 to 9 at 48 kHz, no missing attack or drift");
   for(int meter:{3,4,6}){
    Song m;m.bpm=120;m.num=meter;m.den=meter==6?8:4;m.limit=false;m.setSection({6,105,4,4});
    m.loopA=m.startOf(4);m.loopB=m.startOf(8);m.fixedCycle=true;m.add(keys);u.activate(m);run(10);
    e.loop=true;e.go(m.loopA);e.send({Action::play});
    auto left=m.frame(m.loopA,48000),right=m.frame(m.loopB,48000);
    int leftToPlay=int(right-left)+23;while(leftToPlay>0){int n=std::min(733,leftToPlay);run(n);leftToPlay-=n;}
    require(e.now==left+23,"Meter change shifted loop");
   }
   say("PASS cycle through 3/4, 4/4 and 6/8 with tempo and meter changes");
  }
  Song full;full.bpm=120;full.limit=false;full.loopB=16;full.master=-12;
  for(int i=0;i<32;++i){
   auto& t=full.add(i==31?wave:keys);t.db=-24;
   if(i<8)t.inserts.push_back({"PurestGain","",false,full.next++});
   for(int j=0;j<4;++j){
    auto& c=full.region(t,j*4.,i==31?2:4,"Part");
    if(i==31)c.audio=audio;else for(int n=0;n<4;++n)full.note(c,36+(i*3+n)%36,n,.92,.48f);
   }
  }
  String compressor;for(auto& [key,xml]:u.catalog)if(parseDesc(xml).name=="Compressor Stereo")compressor=key;
  require(compressor.isNotEmpty(),"Missing stock compressor");full.tracks.front().inserts[0].name=compressor;
  u.activate(full);run(256);u.dock=Studio::effects;u.pluginWindow();require(u.nativePanel!=nullptr,"No native editor");
  e.loop=true;e.send({Action::play});auto begin=now(),last=begin;
  int frames=0,late=0,quiet=0,longestQuiet=0;double worst=0;
  int target=seconds?seconds*100:1700;
  say("32 tracks / 128 regions / 8 inserts / hidden Compressor Stereo window / 480 frames at 48000 Hz");
  for(int i=0;i<target;++i){
   if(i%100==1)u.press(60+i/100%5);
   if(i%100==71)u.releaseKeys();
   if(i%200==25&&i<180000){
    int id=full.tracks[2].id;
    u.timingEdit("Move note",[&](Song& s){s.track(id)->clips[1].notes.front().pitch=55+(i/200)%7;},{id});
    u.writeFX(full.tracks[3].id,full.tracks[3].inserts[0].id,0,(i/200)%2?.4f:.6f,true);
   }
   auto start=now();float peak=run(480);double ms=now()-start;
   worst=std::max(worst,ms);if(ms>10.)++late;frames+=480;
   if(peak<1.e-7f)++quiet;else quiet=0;longestQuiet=std::max(quiet,longestQuiet);
   if(i%100==80)for(auto& lit:e.lit)require(!lit,"Stuck live note");
   require(e.running&&!e.misses&&quiet<100,"Unexpected transport stop, missing release or prolonged silence");
   if(seconds&&i%20==0)MessageManager::getInstance()->runDispatchLoopUntil(1);
   if(seconds){
    double delay=begin+10.*(i+1)-now();if(delay>=1)Thread::sleep(std::min(10,int(delay)));
   }
   if(now()-last>=60000||i+1==target){
    say(String(frames/48000)+" audio seconds   /   "+String((now()-begin)/1000.,1)+" wall seconds   /   "+String(late)+" over budget   /   worst "+String(worst,3)+" ms   /   longest quiet "+String(longestQuiet*10)+" ms");
    last=now();
   }
  }
  u.releaseKeys();run(480);e.send({Action::stop});run(480);u.closeNative(false);
  say("Workload completed");return 0;
 }catch(const std::exception& x){say("FAIL "+String(x.what()));return 1;}
}
}
