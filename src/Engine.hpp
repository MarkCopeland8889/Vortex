#pragma once
#include "Voice.hpp"
namespace va {
using Catalog=std::map<String,String>;
inline unique_ptr<Processor> create(const String& name,const String& state,double rate,bool offline,const Catalog& trusted){
 if(knownFX(name))return make_unique<Legacy>(effectFile(name),rate,false,state);
 auto it=trusted.find(name);require(it!=trusted.end(),"Select the missing VST3 in Plug-ins before rendering");
 return make_unique<Native>(it->second,rate,state,offline);
}
struct Chain {
 vector<unique_ptr<Processor>> fx;
 int latency=0;
 vector<vector<std::pair<String,float>>> controls;
 void prepare(const vector<Fx>& chain,double rate,bool offline,const Catalog& trusted){
  for(auto& f:chain){
   if(f.bypass)continue;
   fx.push_back(create(f.name,f.state,rate,offline,trusted));latency+=fx.back()->latency();
   auto& params=controls.emplace_back();
   if(knownFX(f.name))for(int i=0;i<fx.back()->count();++i)params.emplace_back(fx.back()->label(i),fx.back()->read(i));
  }
 }
 void run(Buffer& a,MidiBuffer& m,int n,const ClockInfo& clock){
  for(auto& p:fx){m.clear();p->process(a,m,n,clock);}
 }
};
struct Strip {
 const Track& t;
 Buffer bus{2,block},post{2,block},pre{2,block};
 MidiBuffer midi;Synth synth;
 Chain fx;
 unique_ptr<Processor> instrument;
 unique_ptr<granite::Engine> duck;
 Align before,after;
 vector<Event> events;
 int depth=0,keyIndex=-1,parent=-1,sendIdx=-1;
 bool audible=true,direct=true;
 std::atomic<float> peak{0},reduction{0},db,pan;
 explicit Strip(const Track& track):t(track),db(t.db),pan(t.pan){midi.ensureSize(65536);}
 void reset(){synth.voices={};before.clear();after.clear();if(duck)duck->reset();}
 void prepare(const Song& s,double rate,bool offline,const Catalog& trusted,bool suspended){
  synth.bpm=s.bpm;parent=s.index(t.parent);sendIdx=s.index(t.sendBus);keyIndex=s.index(t.side);
  for(auto id=t.parent;id;id=s.tracks[s.index(id)].parent)++depth;
  if(!suspended&&t.sound==external)instrument=create(t.instrument,t.voiceState,rate,offline,trusted);
  if(!suspended)fx.prepare(t.inserts,rate,offline,trusted);
  if(instrument)fx.latency+=instrument->latency();
  require(t.sound!=group||fx.latency==0,"Choose a zero-latency processor for this group");
  if(t.side){
   duck=make_unique<granite::Engine>();duck->p[granite::kSidechain]=1;duck->p[granite::kCeiling]=0;
   duck->p[granite::kRelease]=t.relMs;duck->p[granite::kLookahead]=2;duck->setSampleRate((float)rate);
  }
  struct Onset {Frame start,until; Note note;};
  vector<Onset> starts;
  for(auto& clip:t.clips)for(auto n:clip.notes){
   auto at=s.frame(clip.at+n.at,rate);starts.push_back({at,std::max(at+1,s.frame(clip.at+n.at+n.len,rate)),n});
  }
  std::sort(starts.begin(),starts.end(),[](auto& a,auto& b){return a.start<b.start;});
  std::unordered_map<Id,size_t> links;
  for(auto& onset:starts){
   auto n=onset.note;auto tied=links.find(n.tie);
   if(n.tie&&tied!=links.end()){
    auto i=tied->second;
    if(events[i].key==n.pitch&&events[i].until==onset.start){
     events[i].until=events[i+1].time=onset.until;links[n.id]=i;continue;
    }
   }
   links[n.id]=events.size();
   events.push_back({onset.start,n.pitch,n.vel,n.id,onset.until});
   events.push_back({onset.until,n.pitch,0,n.id});
  }
  std::sort(events.begin(),events.end(),[](auto a,auto b){return a.time<b.time||(a.time==b.time&&a.vel<b.vel);});
 }
 void source(const Song& s,double rate,Frame start,int n,bool running,const ClockInfo& clock){
  bus.clear();int offset=0;
  if(t.sound==external&&!instrument){midi.clear();before.run(bus,n);return;}
  if(running){
   if(t.sound==wave)for(auto& clip:t.clips){
    Frame at=s.frame(clip.at,rate),end=s.frame(clip.end(),rate);
    if(at>=start+n||end<=start)continue;
    const auto& audio=*clip.audio;
    for(int i=(int)std::max<Frame>(0,at-start);i<n&&start+i<end;++i){
     double time=(start+i-at)/rate,remaining=(end-start-i)/rate;
     double pos=(clip.offset+(clip.reverse?remaining:time))*audio.rate-(clip.reverse?1:0);
     pos=std::max(0.,pos);int j=int(pos);if(j>=audio.b.getNumSamples())continue;
     float gain=clip.gain*float(std::min({1.,time/std::max(.000000001,clip.fadeIn)+(clip.fadeIn==0),remaining/std::max(.000000001,clip.fadeOut)}));
     for(int ch=0;ch<2;++ch){auto* r=audio.b.getReadPointer(ch);int k=std::min(j+1,audio.b.getNumSamples()-1);bus.addSample(ch,i,gain*(r[j]+float(pos-j)*(r[k]-r[j])));}
    }
   }
   auto it=std::lower_bound(events.begin(),events.end(),start,[](const Event& e,Frame when){return e.time<when;});
   for(;it!=events.end()&&it->time<start+n;++it){
    int k=(int)(it->time-start);
    if(instrument){if(midi.getNumEvents()<1500)midi.addEvent(it->vel>0?MidiMessage::noteOn(1,it->key,it->vel):MidiMessage::noteOff(1,it->key),k);}
    else {if(k>offset)synth.render(t,bus,rate,offset,k);offset=k;synth.event(t,*it,rate);}
   }
  }
  if(instrument)instrument->process(bus,midi,n,clock);else synth.render(t,bus,rate,offset,n);
  midi.clear();bus.applyGain(0,n,toGain(t.trim)*(t.polarity?-1.f:1.f));
  fx.run(bus,midi,n,clock);before.run(bus,n);
 }
 void finish(const Strip* key,double ppq,double spb,int n){
  if(key&&duck){
   float gain=toGain(t.keyGain);
   for(int ch=0;ch<2;++ch){
    auto* samples=key->bus.getReadPointer(ch);post.copyFrom(ch,0,samples,n,gain);
    if(t.postKey){
     float pan=key->pan.load();auto balance=std::sqrt(1-std::max(0.f,ch?-pan:pan));auto sourceDb=key->db.load();
     float first=toGain(sourceDb+automationAt(key->t.curve,ppq)),last=toGain(sourceDb+automationAt(key->t.curve,ppq+n/spb));
     post.applyGainRamp(ch,0,n,balance*first,balance*last);
    }
   }
   duck->process(bus.getReadPointer(0),bus.getReadPointer(1),post.getWritePointer(0),post.getWritePointer(1),n,post.getReadPointer(0),post.getReadPointer(1));
   reduction.store(duck->meterGr());
  }else for(int ch=0;ch<2;++ch)post.copyFrom(ch,0,bus,ch,0,n);
  after.run(post,n);
  for(int ch=0;ch<2;++ch)pre.copyFrom(ch,0,post,ch,0,n);
  float vol=db.load(),p=pan.load();
  float a=toGain(vol+automationAt(t.curve,ppq)),b=toGain(vol+automationAt(t.curve,ppq+n/spb));
  for(int ch=0;ch<2;++ch){
   float bal=std::sqrt(1-std::max(0.f,ch?-p:p));post.applyGainRamp(ch,0,n,a*bal,b*bal);
  }
  peak=post.getMagnitude(0,n);
 }
};
struct Renderer {
 Song song;double rate;
 int lag=0;
 vector<unique_ptr<Strip>> strips;
 Buffer mix{2,block},sum{2,block};
 granite::Engine limiter;
 ClockInfo clock;Chain master; MidiBuffer scratch;
 std::atomic<float> volume,peakL{0},peakR{0},reduction{0};
 Renderer(const Song& s,double hz,const Catalog& catalog={},bool offline=false,bool suspended=false):song(s),rate(hz),volume(s.master){
  song.validate();require(finite(hz,8000,384000),"Invalid sample rate");
  bool anySolo=std::any_of(s.tracks.begin(),s.tracks.end(),[](auto& t){return t.solo;});
  int maxInsert=0,maxDuck=0;
  for(auto& t:song.tracks){
   auto r=make_unique<Strip>(t);r->prepare(song,rate,offline,catalog,suspended);
   maxInsert=std::max(maxInsert,r->fx.latency);if(r->duck)maxDuck=std::max(maxDuck,(int)r->duck->latency());
   bool solo=t.solo;
   for(auto p=r->parent;p>=0;p=s.index(s.tracks[p].parent))solo|=s.tracks[p].solo;
   r->direct=!anySolo||solo||t.sound==group;
   if(r->sendIdx>=0)solo|=s.tracks[r->sendIdx].solo;
   r->audible=!t.mute&&!t.ghost&&(!anySolo||solo||t.sound==group);
   strips.push_back(std::move(r));
  }
  for(auto& r:strips){
   r->before.setup(maxInsert-r->fx.latency);
   r->after.setup(r->t.sound==group?0:maxDuck-(r->duck?(int)r->duck->latency():0));
  }
  limiter.p[granite::kCeiling]=song.ceiling;limiter.p[granite::kGain]=song.drive;
  limiter.p[granite::kTruePeakLimit]=1;limiter.setSampleRate((float)rate);
  if(!suspended)master.prepare(song.inserts,rate,offline,catalog);
  lag=maxInsert+maxDuck+master.latency+(s.limit?(int)limiter.latency():0);
  scratch.ensureSize(16384);
 }
 Strip* strip(int id){int i=song.index(id);return i<0?nullptr:strips[i].get();}
 // No allocation or reclamation at the callback boundary. Only migrate matching voices.
 void carryVoices(const Renderer& old,Frame at){
  for(auto& strip:strips){
   int prev=old.song.index(strip->t.id);if(prev<0)continue;
   auto& last=*old.strips[prev];
   if(last.t.sound!=strip->t.sound||strip->instrument||last.t.sample.get()!=strip->t.sample.get())continue;
   int index=0;
   for(auto& voice:last.synth.voices)if(voice.alive){
    bool keep=voice.uid<0||voice.releaseStep>0||voice.kind>=kick&&voice.kind<=hats;
    if(!keep){
     auto it=std::lower_bound(strip->events.begin(),strip->events.end(),voice.offset,[](auto& e,Frame f){return e.time<f;});
     for(int n=0;n<128&&it!=strip->events.end()&&it->time==voice.offset;++n,++it)
      if(it->uid==voice.uid&&it->key==voice.key&&it->until>=at){keep=true;break;}
    }
    if(keep)strip->synth.voices[index++]=voice;
   }
  }
 }
 void live(int id,int note,float vel){
  auto* r=strip(id);if(!r||!r->t.midi()||(r->t.sound==external&&!r->instrument))return;
  if(r->instrument)r->midi.addEvent(vel>0?MidiMessage::noteOn(1,note,vel):MidiMessage::noteOff(1,note),0);
  else r->synth.event(r->t,{0,note,vel,-note-1},rate);
 }
 void panic(){
  for(auto& r:strips){
   r->synth.voices={};r->midi.clear();if(r->instrument){r->midi.addEvent(MidiMessage::allNotesOff(1),0);r->midi.addEvent(MidiMessage::allSoundOff(1),0);}
  }
 }
 void reset(){panic();limiter.reset();for(auto& r:strips)r->reset();}
 void render(Frame start,int n,bool playing){
  ScopedNoDenormals noDenormals;
  auto section=song.atFrame(start,rate);
  const double spb=rate*60./section.tempo,ppq=song.beatAt(start,rate);
  clock.set(rate,start,ppq,section.tempo,section.num,section.den,playing);
  clock.pos.setPpqPositionOfLastBarStart(section.startOf(section.barAt(ppq)));sum.clear();
  int deepest=0;
  for(auto& r:strips){
   r->synth.bpm=section.tempo;
   if(r->t.sound!=group)r->source(song,rate,start,n,playing,clock);
   else {r->bus.clear();deepest=std::max(deepest,r->depth);}
  }
  auto route=[&](Strip& r){
   auto* dest=r.parent<0?&sum:&strips[r.parent]->bus;
   if(!r.audible)return;
   if(r.direct)for(int ch=0;ch<2;++ch)dest->addFrom(ch,0,r.post,ch,0,n);
   if(r.sendIdx>=0){
    auto& returnBus=strips[r.sendIdx]->bus;auto& tap=r.t.preSend?r.pre:r.post;
    for(int ch=0;ch<2;++ch){
     float bal=std::sqrt(1-std::max(0.f,ch?-r.t.sendPan:r.t.sendPan));
     returnBus.addFrom(ch,0,tap,ch,0,n,toGain(r.t.sendDb)*bal);
    }
   }
  };
  for(auto& r:strips)if(r->t.sound!=group){
   r->finish(r->keyIndex<0?nullptr:strips[r->keyIndex].get(),ppq,spb,n);route(*r);
  }
  for(int d=deepest;d>=0;--d)for(auto& r:strips)if(r->t.sound==group&&r->depth==d){
   r->bus.applyGain(0,n,toGain(r->t.trim)*(r->t.polarity?-1.f:1.f));
   r->fx.run(r->bus,r->midi,n,clock);r->finish(nullptr,ppq,spb,n);route(*r);
  }
  master.run(sum,scratch,n,clock);sum.applyGain(0,n,toGain(volume.load()));
  if(song.limit){
   limiter.process(sum.getReadPointer(0),sum.getReadPointer(1),mix.getWritePointer(0),mix.getWritePointer(1),n);
   reduction=limiter.meterGr();
  }else for(int ch=0;ch<2;++ch)mix.copyFrom(ch,0,sum,ch,0,n);
  for(int ch=0;ch<2;++ch){auto* p=mix.getWritePointer(ch);for(int i=0;i<n;++i)if(!std::isfinite(p[i]))p[i]=0;}
  peakL=mix.getMagnitude(0,0,n);peakR=mix.getMagnitude(1,0,n);
 }
};
inline void renderStems(Renderer& r,const vector<std::pair<Id,File>>& files,double from,double beats,double tail,std::atomic<bool>& stop,std::atomic<float>& progress){
 struct Target { Strip* channel;unique_ptr<TemporaryFile> staged;unique_ptr<AudioFormatWriter> output; };
 vector<Target> targets;
 for(auto& [id,file]:files){
  auto work=make_unique<TemporaryFile>(file);auto stream=soundWriter(work->getFile(),r.rate,32);
  auto* channel=r.strip(id);require(channel,"Missing output for stem");
  targets.push_back({channel,std::move(work),std::move(stream)});
 }
 auto first=r.song.frame(from,r.rate)+r.lag;
 auto total=r.song.frame(from+beats,r.rate)+(Frame)std::llround(tail*r.rate)+r.lag;
 require(total>first&&(total-first)*8<4294960000LL,"Choose a shorter stem range");
 for(Frame pos=0;pos<total;){
  if(stop)throw std::runtime_error("Stems cancelled");
  int n=r.song.slice(pos,(int)std::min<Frame>(block,total-pos),r.rate);r.render(pos,n,true);
  int skip=(int)std::clamp<Frame>(first-pos,0,n);
  if(skip<n)for(auto& t:targets)require(t.output->writeFromAudioSampleBuffer(t.channel->post,skip,n-skip),"Stem write failed");
  pos+=n;progress=float(double(pos)/total);
 }
 AudioFormatManager fm;fm.registerBasicFormats();
 for(auto& t:targets){
  t.output.reset();unique_ptr<AudioFormatReader> reader(fm.createReaderFor(t.staged->getFile()));
  require(reader&&reader->lengthInSamples==total-first&&reader->usesFloatingPointData,"Stem verification failed");
 }
 if(stop)throw std::runtime_error("Stems cancelled");
 for(auto& t:targets)require(t.staged->overwriteTargetFileWithTemporary(),"Could not finalize a stem");
}
inline void bounce(Renderer& r,File file,double beats,double tail=1.25,std::atomic<float>* progress=nullptr,std::atomic<bool>* stop=nullptr,int bits=24,double from=0.,int stem=0){
 require(finite(from,0,100000)&&finite(beats,.000001,200000),"Invalid bounce range");
 auto* channel=stem?r.strip(stem):nullptr;
 if(stem)require(channel,"Missing source for stem");
 TemporaryFile temp(file);auto w=soundWriter(temp.getFile(),r.rate,bits,file.hasFileExtension("flac"));
 auto skipFrames=r.song.frame(from,r.rate)+r.lag;
 auto total=r.song.frame(from+beats,r.rate)+(Frame)std::llround(tail*r.rate)+r.lag;
 require((total-skipFrames)*2*(bits/8)<4294960000LL,"Choose a shorter bounce for this format");
 for(Frame pos=0;pos<total;){
  if(stop&&stop->load())throw std::runtime_error("Bounce cancelled");
  int n=r.song.slice(pos,int(std::min<Frame>(block,total-pos)),r.rate);r.render(pos,n,true);
  int skip=(int)std::clamp<Frame>(skipFrames-pos,0,n);
  auto& audio=channel?channel->post:r.mix;
  if(skip<n)require(w->writeFromAudioSampleBuffer(audio,skip,n-skip),"Could not write bounce");
  pos+=n;if(progress)*progress=float(double(pos)/total);
 }
 w.reset();
 {
  AudioFormatManager fm;fm.registerBasicFormats();
  unique_ptr<AudioFormatReader> decoded(fm.createReaderFor(temp.getFile()));
  require(decoded&&decoded->lengthInSamples==total-skipFrames&&decoded->numChannels==2&&std::abs(decoded->sampleRate-r.rate)<1&&decoded->bitsPerSample==bits,"Decoded result did not match requested format");
  Buffer check(2,4096);
  for(Frame frame=0;frame<decoded->lengthInSamples;frame+=4096){
   if(stop&&stop->load())throw std::runtime_error("Bounce cancelled");
   auto samples=(int)std::min<Frame>(4096,decoded->lengthInSamples-frame);
   require(decoded->read(&check,0,samples,frame,true,true),"Bounce verification failed");
   for(int c=0;c<2;++c)for(int i=0;i<samples;++i)if(!std::isfinite(check.getSample(c,i)))throw std::runtime_error("Nonfinite output");
  }
 }
 require(temp.overwriteTargetFileWithTemporary(),"Cannot save bounce");
}
}
