#pragma once
#include "Voice.hpp"
#include "Banks.hpp"
namespace va {
using Catalog=std::map<String,String>;
inline unique_ptr<Processor> create(const String& name,const String& state,double rate,bool offline,const Catalog& trusted){
 if(customFX(name))return make_unique<SpectrumProcessor>(name,state,rate);
 if(knownFX(name))return make_unique<Legacy>(effectFile(name),rate,false,state);
 auto it=trusted.find(name);require(it!=trusted.end(),"Select the missing VST3 in Plug-ins before rendering");
 return make_unique<Native>(it->second,rate,state,offline);
}
// A nonmodal editor pins only its exact live instance. Each render still owns its own audio graph.
struct EditorLink {
 int track=0,slot=0;
 String pluginId,stored,baseline;
 shared_ptr<Processor> processor;
 String* storedState(Song& s)const{
  auto* t=track?s.track(track):nullptr;
  if(track&&!t)return nullptr;
  if(!slot)return t&&t->sound==external&&t->instrument==pluginId?&t->voiceState:nullptr;
  for(auto& f:t?t->inserts:s.inserts)if(f.id==slot&&f.name==pluginId&&!f.bypass)return &f.state;
  return nullptr;
 }
};
// Slot IDs and track IDs share a unique namespace. Only live sessions can
// collect load failures. Offline rendering remains strict.
using LoadFailures=std::map<int,String>;
struct KeyTap {
 int id=0,delay=0;
 const Buffer* source=nullptr;
 Align align;
 Buffer work{2,block};
 const Buffer* read(int n,bool active){
  if(!source)return nullptr;
  if(!active){work.clear();return &work;}
  for(int i=0;i<2;++i)work.copyFrom(i,0,*source,i,0,n);
  align.run(work,n);return &work;
 }
};
struct Chain {
 struct BuiltIn {SpectrumProcessor* proc=nullptr;unique_ptr<KeyTap> key;};
 vector<BuiltIn> local;
 void resetStudy(){for(auto& x:local){if(x.proc)x.proc->reset();if(x.key)x.key->align.clear();}}
 void connect(int prefix,const std::function<const Buffer*(int)>& find){
  for(auto& x:local)if(x.key){
   x.key->source=find(x.key->id);x.key->align.setup(prefix+x.key->delay);
  }
 }

 vector<shared_ptr<Processor>> fx;
 int latency=0;
 vector<vector<std::pair<String,float>>> controls;
 vector<Fx> loaded;
 int index(int slot)const{
  for(int i=0;i<int(loaded.size());++i)if(loaded[i].id==slot)return i;
  return -1;
 }
 void prepare(const vector<Fx>& chain,double rate,bool offline,const Catalog& trusted,const EditorLink* link=nullptr,const Chain* previous=nullptr,LoadFailures* missing=nullptr){
  for(auto& f:chain){
   if(f.bypass)continue;
   // Keep unchanged processors and metadata across compatible graph swaps.
   int match=-1;
   if(previous)for(int i=0;i<int(previous->loaded.size());++i){
    auto& old=previous->loaded[i];
    if(old.id==f.id&&old.name==f.name&&old.state==f.state&&old.settings==f.settings){match=i;break;}
   }
   if(link&&link->slot==f.id)fx.push_back(link->processor);
   else if(match>=0)fx.push_back(previous->fx[match]);
   else{
    unique_ptr<Processor> p;
    try{p=create(f.name,f.state,rate,offline,trusted);}
    catch(const std::exception& ex){
     if(!missing)throw;
     (*missing)[f.id]=ex.what();continue;
    }
    if(!f.settings.empty())for(int i=0;i<p->count();++i){
     auto it=f.settings.find(p->parameterKey(i));
     if(it!=f.settings.end()&&p->writable(i))p->write(i,it->second);
    }
    fx.push_back(std::move(p));
   }
   auto& entry=local.emplace_back();
   if(customFX(f.name)){
    entry.proc=static_cast<SpectrumProcessor*>(fx.back().get());
    int id=CurveFX::decode(f.state).key;
    if(id){entry.key=make_unique<KeyTap>();entry.key->id=id;entry.key->delay=latency;}
   }
   loaded.push_back(f);
   latency+=fx.back()->latency();
   if(match>=0&&previous->fx[match]==fx.back()){controls.push_back(previous->controls[match]);continue;}
   auto& params=controls.emplace_back();
   for(int i=0;i<fx.back()->count();++i)params.emplace_back(fx.back()->label(i),fx.back()->read(i));
  }
 }
 void run(Buffer& a,MidiBuffer& m,int n,const ClockInfo& clock,bool keysActive=true){
  for(size_t i=0;i<fx.size();++i){
   m.clear();auto& entry=local[i];
   if(entry.key)entry.proc->keyedProcess(a,n,entry.key->read(n,keysActive));
   else fx[i]->process(a,m,n,clock);
  }
 }
};
struct Target {
 String key,name,section;
 float value=0,low=0,high=1;
 float map(float v)const{return low+v*(high-low);}
 float norm(float v)const{return std::clamp((v-low)/(high-low),0.f,1.f);}
};
struct Modulation {
 struct Write {
  Target target;const Envelope* curve;
  float* scalar=nullptr;int* discrete=nullptr;Processor* fx=nullptr;int param=0;float last=-10000;
 };
 vector<Target> targets;vector<Write> writes;
 // The owner posts scalars into a bounded queue. The renderer applies them
 // before automation. A read-enabled lane retains priority over the panel.
 struct Change{float* where=nullptr;float value=0;};
 std::array<Change,128> updates{};
 std::atomic<int> first{0},next{0};
 void adjust(float& field,float value){
  int i=next.load(),j=(i+1)%int(updates.size());
  if(j==first.load())return;
  updates[i]={&field,value};next=j;
 }
 void prepare(Automation& lanes,float gain,float balance,Track* track,const vector<Fx>& chain,Chain& active,Processor* instrument=nullptr){
  targets.push_back({"volume","Volume","",gain,-72,12});targets.push_back({"pan","Pan","",balance,-1,1});
  if(!track)targets.push_back({"tempo","Tempo","",120,30,300});
  auto add=[&](Target t,float* f=nullptr,int* i=nullptr,Processor* proc=nullptr,int p=0){
   targets.push_back(t);auto* curve=lanes.find(t.key);
   if(curve&&curve->enabled&&!curve->points.empty())writes.push_back({t,curve,f,i,proc,p});
  };
  if(track){
   auto& t=*track;
   add({"trim","Trim","Channel",t.trim,-24,24},&t.trim);
   if(t.sendBus){add({"send","Send level","Channel",t.sendDb,-72,12},&t.sendDb);add({"sendpan","Send pan","Channel",t.sendPan,-1,1},&t.sendPan);}
   if(t.side){
    add({"key","Sidechain trim","Channel",t.keyGain,0,36},&t.keyGain);
    add({"release","Sidechain release","Channel",t.relMs,1,2000},&t.relMs);
   }
   auto knob=[&](String id,String title,float& f,float lo=0,float hi=1){add({"s."+id,title,"Synth",f,lo,hi},&f);};
   auto step=[&](String id,String title,int& i,float lo,float hi){add({"s."+id,title,"Synth",float(i),lo,hi},nullptr,&i);};
   if(t.sound<=lead){
    knob("tone","Filter cutoff",t.tone);knob("peak","Resonance",t.resonance);knob("env","Filter envelope",t.env,-1,1);
    knob("lfo","LFO depth",t.wobble);knob("width","Pulse width",t.width,.05f,.95f);
    knob("blend","Oscillator mix",t.blend);knob("detune","Detune",t.detune,0,2);
    knob("sub","Sub",t.sub);knob("noise","Noise",t.noise);knob("drive","Drive",t.drive);
    knob("attack","Attack",t.attack,0,4);knob("decay","Decay",t.decay,0,4);
    knob("sustain","Sustain",t.sustain);knob("release","Release",t.release,0,8);
    step("oscA","Oscillator A",t.oscA,0,5);step("oscB","Oscillator B",t.oscB,0,5);
    step("interval","Interval",t.interval,-24,24);step("mode","Filter mode",t.mode,0,2);
   }
   if(t.sound==sampler){step("root","Sample root",t.root,0,127);knob("attack","Attack",t.attack,0,2);knob("release","Release",t.release,0,3);}
   if(t.sound>=kick&&t.sound<=hats)knob("tone","Tone",t.tone);
  }
  // IDs come from the processor and insert identity, independent of visual ordering.
  auto plugin=[&](Processor& p,String key,String group){
   for(int i=0;i<p.count();++i)if(p.writable(i)){
    String name=p.label(i).trim();if(name.isEmpty())name="Parameter "+String(i+1);
    add({key+"."+p.parameterKey(i),name,group,p.read(i)},nullptr,nullptr,&p,i);
   }
  };
  if(instrument&&track)plugin(*instrument,track->instrument,"Synth / "+instrument->title());
  for(int k=0;k<int(chain.size());++k){
   auto j=active.index(chain[k].id);if(j<0)continue;
   auto& p=*active.fx[j];plugin(p,"fx."+String(chain[k].id),"Insert "+String(k+1)+" / "+p.title());
  }
 }
 void run(double pos){
  int i=first.load(),end=next.load();
  for(;i!=end;i=(i+1)%int(updates.size())){
   auto& change=updates[i];*change.where=change.value;
   for(auto& w:writes)if(w.scalar==change.where)w.last=-10000;
  }
  first=i;
  for(auto& w:writes){
   float v=w.target.map(w.curve->at(pos));if(w.last==v)continue;w.last=v;
   if(w.scalar)*w.scalar=v;else if(w.discrete)*w.discrete=int(std::round(v));else w.fx->automate(w.param,v);
  }
 }
};
inline float automatedGain(const Envelope* curve,double pos,float raw){
 return curve&&curve->enabled&&!curve->points.empty()?84*curve->at(pos)-72:raw;
}
inline float automatedPan(const Envelope* curve,double pos,float raw){
 return curve&&curve->enabled&&!curve->points.empty()?2*curve->at(pos)-1:raw;
}
struct SignatureVoice {
 sg::Engine engine;
 std::atomic<int> budget{1},steals{0};
 std::array<sg::Setup,3> patches;int front=0,back=2;std::atomic<int> middle{1};
 int bpm=120;
 SignatureVoice(const sg::Sound& sound,double sr,double tempo){
  bpm=std::clamp(roundToInt(tempo),40,240);engine.prepare(float(sr));publish(sound);sync();
 }
 void publish(const sg::Sound& s){
  auto& p=patches[back];p=s;p.patch.transpose=0;p.patch.bpm=bpm;
  back=middle.exchange(back|4)&3;
 }
 void sync(){if(middle.load()&4){front=middle.exchange(front)&3;engine.configure(patches[front].patch);}}
 void note(const Event& e){
  if(!e.vel){engine.up(e.uid);return;}
  auto& a=e.expression;
  sg::Hit hit{e.uid,e.gesture,e.key,a.count>1?a.root:e.key,a.count>1?a.root:e.key,a.role,a.rank,a.count,a.order,a.pass,0,e.vel};
  engine.down(patches[front],hit);
 }
 void render(Buffer& b,int start,int end){
  for(int k=start;k<end;++k){auto y=engine.sample(patches[front]);b.setSample(0,k,y.l);b.setSample(1,k,y.r);}
  budget=engine.budget();steals=engine.steals;
 }
};
struct Strip {
 shared_ptr<SignatureVoice> signature;
 std::array<float,16> macroValues{};
 void bindMacros(){
  if(!signature)return;
  macroValues.fill(-1.f);
  for(int i=0;i<16;++i){
   Target info{"singularity.macro."+String(i+1),"Macro "+String(i+1),"Synth / VORTEX Singularity",t.signature->patch.macro[i]};
   mod.targets.push_back(info);
   auto* a=t.lanes.find(info.key);
   if(a&&a->enabled&&!a->points.empty())mod.writes.push_back({info,a,&macroValues[i]});
  }
 }
 void perform(Event e,double sr){if(signature)signature->note(e);else synth.event(t,e,sr);}
 void generate(double sr,int pos,int end){if(signature)signature->render(bus,pos,end);else synth.render(t,bus,sr,pos,end);}
 Modulation mod;
 const Envelope *level=nullptr,*balance=nullptr;
 float gainAt(double at)const{return toGain(automatedGain(level,at,db.load())+automationAt(t.curve,at));}
 float panAt(double at)const{return automatedPan(balance,at,pan.load());}
 Track& t;
 Buffer bus{2,block},post{2,block},pre{2,block};
 MidiBuffer midi;Synth synth;
 Chain fx;
 shared_ptr<Processor> instrument;
 String loadedVoice;
 unique_ptr<granite::Engine> duck;
 Align before,after,instrumentDelay,directAlign,sendAlign,stemAlign;
 Buffer keyBus{2,block},sendScratch{2,block};
 bool keyUsed=false;
 void processInserts(int n,const ClockInfo& clock){
  if(!((t.sound==external||t.sound==bankSound)&&!instrument))fx.run(bus,midi,n,clock);
  before.run(bus,n);
 }
 // The owner prepares a note-on index for each pitch. A discontinuity can
 // restore a sustained note in bounded time without walking the entire score.
 struct Starts {
  std::array<vector<int>,128> byKey;
  void build(const vector<Event>& events){
   for(auto& v:byKey)v.clear();
   for(int i=0;i<int(events.size());++i)if(events[i].vel>0)byKey[events[i].key].push_back(i);
  }
 };
 Starts starts;
 bool needChase=true;
 vector<Event> events;
 static vector<Event> scoreFor(const Song& s,const Track& t,double rate){
  vector<Event> events;
  for(auto& onset:performance(t,[&](double beat){return s.frame(beat,rate);})){
   auto n=onset.note;n.pitch=s.pitchFor(t,n.pitch);if(n.pitch<0||n.pitch>127||(t.sound==kit&&!t.padActive(n.pitch-36)))continue;
   events.push_back({onset.start,n.pitch,n.vel,n.id,onset.until,0,n.expression});
   events.push_back({onset.until,n.pitch,0,n.id});
  }
  std::sort(events.begin(),events.end(),[](auto a,auto b){return a.time<b.time||(a.time==b.time&&a.vel<b.vel);});
  return events;
 }
 // The UI writes a spare timeline. The audio thread only exchanges indices
 // at a block boundary. A mouse move never rebuilds plug-ins or waits for DSP.
 struct Timeline {vector<Event> events;Starts starts;vector<Region> waves;bool active=false;};
 std::array<Timeline,3> timelines;
 std::atomic<int> middle{1};
 int writing=2,reading=0;
 // Score ownership is separate from incoming notes. Track overlapping score
 // attacks by identity so editing or seeking cannot consume a live release.
 std::array<Event,512> sounding{};
 void scoreNote(Event e,int at){
  auto* owner=&sounding[e.key];
  if(e.vel>0){
   if(owner->vel){
    if(owner->uid==e.uid)return;
    auto it=std::find_if(sounding.begin()+128,sounding.end(),[&](auto& v){return !v.vel||v.uid==e.uid;});
    if(it==sounding.end()||it->vel)return;owner=&*it;
   }
   *owner=e;midiAttack(e.key,e.vel,at);
  }else{
   if(owner->uid!=e.uid){
    auto it=std::find_if(sounding.begin()+128,sounding.end(),[&](auto& v){return v.vel&&v.uid==e.uid;});
    if(it==sounding.end())return;owner=&*it;
   }
   *owner={};midiAttack(e.key,0,at);
  }
 }
 std::array<int,128> voicesByKey{};
 void midiAttack(int pitch,float vel,int at){
  auto& count=voicesByKey[pitch];
  if(vel>0){
   if(count++)midi.addEvent(MidiMessage::noteOff(1,pitch),at);
   midi.addEvent(MidiMessage::noteOn(1,pitch,vel),at);
  }else if(count>0&&!--count)midi.addEvent(MidiMessage::noteOff(1,pitch),at);
 }
 void preview(const Song& s,const Track* track,double rate){
  auto& dst=timelines[writing];dst.active=track!=nullptr;
  if(track&&track->sound==wave)dst.waves=track->clips;
  else if(track){dst.events=scoreFor(s,*track,rate);dst.starts.build(dst.events);}
  writing=middle.exchange(writing|4)&3;
 }
 const vector<Region>& playingAudio()const{return timelines[reading].active?timelines[reading].waves:t.clips;}
 const vector<Event>& playingEvents()const{return timelines[reading].active?timelines[reading].events:events;}
 void releaseMoved(const vector<Event>& next,Frame at,double rate){
  auto stays=[&](Frame time,int uid,int key){
   auto it=std::lower_bound(next.begin(),next.end(),time,[](auto& e,Frame f){return e.time<f;});
   for(int i=0;i<128&&it!=next.end()&&it->time==time;++i,++it)
    if(it->uid==uid&&it->key==key&&it->vel>0&&it->until>=at)return true;
   return false;
  };
  if(signature){
   for(auto& e:sounding)if(e.vel>0&&!stays(e.time,e.uid,e.key)){signature->engine.up(e.uid);e={};}
  }else if(instrument){
   for(auto& e:sounding)if(e.vel>0&&!stays(e.time,e.uid,e.key)){
    midiAttack(e.key,0,0);e={};
   }
  }else{
   for(auto& v:synth.voices)if(v.alive&&v.uid>0&&!v.releaseStep&&!stays(v.offset,v.uid,v.key))v.off(t.release,rate);
  }
 }
 int depth=0,keyIndex=-1,parent=-1,sendIdx=-1;
 bool audible=true,direct=true;
 std::atomic<float> peak{0},reduction{0},db,pan;
 explicit Strip(Track& track):t(track),db(t.db),pan(t.pan){midi.ensureSize(65536);}
 void reset(){if(signature)signature->engine.panic();synth.voices={};voicesByKey={};before.clear();after.clear();fx.resetStudy();instrumentDelay.clear();directAlign.clear();sendAlign.clear();stemAlign.clear();if(duck)duck->reset();}
 void prepare(const Song& s,double rate,bool offline,const Catalog& trusted,bool suspended,Strip* previous,const EditorLink* link,LoadFailures* missing){
  if(t.sound==singularity){
   if(previous&&previous->signature&&previous->t.signature==t.signature)signature=previous->signature;
   else signature=make_shared<SignatureVoice>(*t.signature,rate,s.bpm);
  }
  synth.bpm=s.bpm;parent=s.index(t.parent);sendIdx=s.index(t.sendBus);keyIndex=s.index(t.side);
  for(auto id=t.parent;id;id=s.tracks[s.index(id)].parent)++depth;
  if(!suspended&&t.sound==external){
   loadedVoice=t.voiceState;
   if(link&&link->track==t.id&&!link->slot)instrument=link->processor;
   else if(previous&&previous->t.instrument==t.instrument&&previous->loadedVoice==t.voiceState&&previous->instrument&&previous->t.lanes.lanes.empty())instrument=previous->instrument;
   else try{instrument=create(t.instrument,t.voiceState,rate,offline,trusted);}
   catch(const std::exception& ex){if(!missing)throw;(*missing)[t.id]=ex.what();}
  }

  if(!suspended)fx.prepare(t.inserts,rate,offline,trusted,link,previous&&previous->t.lanes.lanes.empty()?&previous->fx:nullptr,missing);
  if(instrument)fx.latency+=instrument->latency();
  if(t.sound==group)for(size_t i=0;i<fx.fx.size();++i)
   require(fx.local[i].proc||fx.fx[i]->latency()==0,"Choose a zero-latency external processor for this group");
  if(t.side){
   duck=make_unique<granite::Engine>();duck->p[granite::kSidechain]=1;duck->p[granite::kCeiling]=0;
   duck->p[granite::kRelease]=t.relMs;duck->p[granite::kLookahead]=2;duck->setSampleRate((float)rate);
  }
  events=scoreFor(s,t,rate);starts.build(events);
  // Reuse the streaming pool. carryVoices releases any changed scheduled notes.
  if(!suspended&&t.sound==bankSound){
   if(previous&&previous->t.sound==bankSound&&previous->t.soundFile==t.soundFile&&previous->t.program==t.program)
    instrument=previous->instrument;
   if(!instrument)try{instrument=make_shared<LibraryVoice>(t,rate,offline);}
   catch(const std::exception& ex){if(!missing)throw;(*missing)[t.id]=ex.what();}
  }
 }
 void signatureEvent(Event ev){
  if(ev.vel>0){
   for(auto& v:sounding)if(!v.vel||!signature->engine.find(v.uid)){v=ev;break;}
  }else for(auto& v:sounding)if(v.uid==ev.uid){v={};break;}
  signature->note(ev);
 }
 void chase(Frame start,double rate){
  needChase=false;
  if(!start||!t.midi()||t.sound==kit||(t.sound>=kick&&t.sound<=hats)||t.sound==sampler
     ||(t.sound==bankSound&&t.soundFile.startsWith("Salamander/")))return;
  const auto& events=playingEvents();
  const auto& index=timelines[reading].active?timelines[reading].starts:starts;
  for(auto& positions:index.byKey){
   if(positions.empty())continue;
   auto next=std::lower_bound(positions.begin(),positions.end(),start,[&](int i,Frame frame){return events[i].time<frame;});
   // Reconstruct up to the last 32 overlaps on each key. No history scan
   // on the audio callback. Exact-boundary starts are handled by source().
   for(int i=0;i<32&&next!=positions.begin();++i){
    const auto& ev=events[*--next];if(ev.until<=start)continue;
    if(signature){
     if(!signature->engine.find(ev.uid))signatureEvent(ev);
    }else if(instrument){
     if(midi.getNumEvents()>=1500)break;
     if(std::none_of(sounding.begin(),sounding.end(),[&](auto& v){return v.vel&&v.uid==ev.uid;}))scoreNote(ev,0);
    }else{
     auto matches=[&](auto& v){return v.alive&&!v.releaseStep&&v.uid==ev.uid&&v.key==ev.key;};
     if(!std::any_of(synth.voices.begin(),synth.voices.end(),matches))synth.event(t,ev,rate);
    }
   }
  }
 }
 void source(const Song& s,double rate,Frame start,int n,bool running,const ClockInfo& clock,int monitor=0){
  bus.clear();int offset=0;if(signature){signature->sync();signature->engine.applyMacros(macroValues);signature->patches[signature->front].patch.bpm=std::clamp(roundToInt(synth.bpm),40,240);}
  if(middle.load()&4){
   reading=middle.exchange(reading)&3;
   releaseMoved(playingEvents(),start,rate);needChase=true;
  }
  if((t.sound==external||t.sound==bankSound)&&!instrument){midi.clear();if(keyUsed)keyBus.clear();return;}
  if(running){
   if(needChase)chase(start,rate);
   if(t.sound==wave)for(auto& clip:playingAudio()){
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
   const auto& schedule=playingEvents();
   auto it=std::lower_bound(schedule.begin(),schedule.end(),start,[](const Event& e,Frame when){return e.time<when;});
   for(;it!=schedule.end()&&it->time<start+n;++it){
    int k=(int)(it->time-start);
    if(instrument){
     if(midi.getNumEvents()<1500){
      scoreNote(*it,k);
     }
    }
    else {if(k>offset)generate(rate,offset,k);offset=k;if(signature)signatureEvent(*it);else perform(*it,rate);}
   }
  }
  if(instrument)instrument->process(bus,midi,n,clock);else generate(rate,offset,n);
  midi.clear();bus.applyGain(0,n,toGain(t.trim)*(t.polarity?-1.f:1.f));
  if(!monitor){
   instrumentDelay.run(bus,n);
   if(keyUsed)for(int ch=0;ch<2;++ch)keyBus.copyFrom(ch,0,bus,ch,0,n);
  }else if(monitor!=1)fx.run(bus,midi,n,clock,false);
 }
 void finish(const Strip* key,double ppq,double spb,int n,bool directPath=false){
  if(key&&duck){
   duck->p[granite::kRelease]=t.relMs;
   float gain=toGain(t.keyGain);
   for(int ch=0;ch<2;++ch){
    auto* samples=key->bus.getReadPointer(ch);post.copyFrom(ch,0,samples,n,gain);
    if(t.postKey){
     float pan=key->panAt(ppq);auto balance=std::sqrt(1-std::max(0.f,ch?-pan:pan));
     float first=key->gainAt(ppq),last=key->gainAt(ppq+n/spb);
     post.applyGainRamp(ch,0,n,balance*first,balance*last);
    }
   }
   duck->process(bus.getReadPointer(0),bus.getReadPointer(1),post.getWritePointer(0),post.getWritePointer(1),n,post.getReadPointer(0),post.getReadPointer(1));
   reduction.store(duck->meterGr());
  }else for(int ch=0;ch<2;++ch)post.copyFrom(ch,0,bus,ch,0,n);
  if(!directPath)after.run(post,n);
  for(int ch=0;ch<2;++ch)pre.copyFrom(ch,0,post,ch,0,n);
  float p=panAt(ppq);
  float a=gainAt(ppq),b=gainAt(ppq+n/spb);
  for(int ch=0;ch<2;++ch){
   float bal=std::sqrt(1-std::max(0.f,ch?-p:p));post.applyGainRamp(ch,0,n,a*bal,b*bal);
  }
  peak=post.getMagnitude(0,n);
 }
};
struct Renderer {
 Song song;double rate;Modulation mod;
 const Envelope *level=nullptr,*balance=nullptr;
 int lag=0;
 vector<unique_ptr<Strip>> strips;
 Buffer mix{2,block},sum{2,block};
 granite::Engine limiter;
 ClockInfo clock;Chain master; MidiBuffer scratch;
 std::atomic<double> playLength,cycleEnd;
 std::atomic<float> volume,masterBalance,peakL{0},peakR{0},reduction{0};
 LoadFailures unavailable;
 Renderer(const Song& s,double hz,const Catalog& catalog={},bool offline=false,bool suspended=false,Renderer* previous=nullptr,const EditorLink* link=nullptr,bool recover=false):song(s),rate(hz),volume(s.master),masterBalance(s.masterPan){
  auto* missing=recover&&!offline?&unavailable:nullptr;
  song.validate();require(finite(hz,8000,384000),"Invalid sample rate");
  if(previous&&(offline||previous->rate!=rate||previous->song.uid!=song.uid))previous=nullptr;
  playLength=s.length();cycleEnd=s.loopB;
  if(link){
   auto* saved=link->storedState(song);
   if(offline||suspended||!previous||previous->rate!=rate||previous->song.uid!=song.uid||!saved||*saved!=link->stored)link=nullptr;
   if(link&&link->slot){
    auto& before=link->track?previous->strip(link->track)->fx:previous->master;
    auto& after=link->track?song.track(link->track)->inserts:song.inserts;
    for(auto& f:after)if(link&&f.id==link->slot)
     for(auto& old:before.loaded)if(f.id==old.id&&f.settings!=old.settings)link=nullptr;
   }
  }
  bool anySolo=std::any_of(s.tracks.begin(),s.tracks.end(),[](auto& t){return t.solo;});
  int maxInsert=0,maxDuck=0;
  for(auto& t:song.tracks){
   auto r=make_unique<Strip>(t);auto* prev=previous&&!offline&&previous->rate==rate&&previous->song.uid==song.uid?previous->strip(t.id):nullptr;
   r->prepare(song,rate,offline,catalog,suspended,prev,link,missing);
   r->mod.prepare(t.lanes,t.db,t.pan,&t,t.inserts,r->fx,r->instrument.get());r->bindMacros();
   r->level=t.lanes.find("volume");r->balance=t.lanes.find("pan");
   if(r->duck)maxDuck=std::max(maxDuck,(int)r->duck->latency());
   bool solo=t.solo;
   for(auto p=r->parent;p>=0;p=s.index(s.tracks[p].parent))solo|=s.tracks[p].solo;
   r->direct=!anySolo||solo||t.sound==group;
   if(r->sendIdx>=0)solo|=s.tracks[r->sendIdx].solo;
   r->audible=!t.mute&&!t.ghost&&(!anySolo||solo||t.sound==group);
   strips.push_back(std::move(r));
  }
  std::array<int,10> groupLatency{};
  int sourceLag=0;bool hasKey=false;
  for(auto& r:strips){
   if(r->t.sound==group)groupLatency[r->depth]=std::max(groupLatency[r->depth],r->fx.latency);
   if(r->instrument)sourceLag=std::max(sourceLag,r->instrument->latency());
   for(auto& e:r->fx.local)hasKey|=bool(e.key);
  }
  for(auto& f:s.inserts)if(f.name==dynamicsID&&!f.bypass)hasKey|=CurveFX::decode(f.state).key!=0;
  if(!hasKey)sourceLag=0;
  for(auto& r:strips)if(r->t.sound!=group){
   int align=std::max(0,sourceLag-(r->instrument?r->instrument->latency():0));
   r->instrumentDelay.setup(align);maxInsert=std::max(maxInsert,r->fx.latency+align);
  }
  // Every input to a group arrives at the same depth. Short routes skip unused layers via delay lines.
  std::array<int,11> remaining{};
  for(int i=0;i<10;++i)remaining[i+1]=remaining[i]+groupLatency[i];
  int groupLag=remaining.back();
  auto tap=[&](int id)->const Buffer*{auto* v=strip(id);require(v&&v->t.sound!=group,"Missing sidechain key");v->keyUsed=true;return &v->keyBus;};
  for(auto& r:strips){
   bool bus=r->t.sound==group;
   int rest=bus?remaining[r->depth]:groupLag;
   int parent=r->parent>=0?remaining[strips[r->parent]->depth+1]:0;
   r->directAlign.setup(rest-parent);
   if(r->sendIdx>=0)r->sendAlign.setup(rest-remaining[strips[r->sendIdx]->depth+1]);
   r->stemAlign.setup(parent);
   r->before.setup(bus?0:maxInsert-r->fx.latency-r->instrumentDelay.delay);
   r->after.setup(bus?groupLatency[r->depth]-r->fx.latency:maxDuck-(r->duck?(int)r->duck->latency():0));
   r->fx.connect(bus?maxInsert+maxDuck+groupLag-remaining[r->depth+1]-sourceLag:0,tap);
  }
  limiter.p[granite::kCeiling]=song.ceiling;limiter.p[granite::kGain]=song.drive;
  limiter.p[granite::kTruePeakLimit]=1;limiter.setSampleRate((float)rate);
  if(!suspended)master.prepare(song.inserts,rate,offline,catalog,link,previous&&previous->song.lanes.lanes.empty()?&previous->master:nullptr,missing);
  master.connect(maxInsert+maxDuck+groupLag-sourceLag,tap);
  mod.prepare(song.lanes,song.master,song.masterPan,nullptr,song.inserts,master);
  for(bool isDrive:{true,false}){
   auto& v=limiter.p[isDrive?granite::kGain:granite::kCeiling];
   Target target{isDrive?"g.drive":"g.ceiling",isDrive?"Drive":"Ceiling","Insert Master / Granite",v,isDrive?0.f:-18.f,isDrive?24.f:0.f};
   mod.targets.push_back(target);auto* a=song.lanes.find(target.key);
   if(a&&a->enabled&&!a->points.empty())mod.writes.push_back({target,a,&v});
  }
  level=song.lanes.find("volume");balance=song.lanes.find("pan");
  lag=maxInsert+maxDuck+groupLag+master.latency+(s.limit?(int)limiter.latency():0);
  scratch.ensureSize(16384);
 }
 Strip* strip(int id){int i=song.index(id);return i<0?nullptr:strips[i].get();}
 shared_ptr<Processor> processorAt(int trackId,int slotId){
  auto* r=strip(trackId);if(trackId&&!r)return {};
  if(!slotId)return r?r->instrument:nullptr;
  auto& chain=r?r->fx:master;
  auto i=chain.index(slotId);
  return i<0?nullptr:chain.fx[i];
 }
 // No allocation or reclamation at the callback boundary. Only migrate matching voices.
 void carryVoices(const Renderer& old,Frame at){
  for(auto& strip:strips){
   int prev=old.song.index(strip->t.id);if(prev<0)continue;
   auto& last=*old.strips[prev];
   if(strip->signature&&strip->signature==last.signature){strip->sounding=last.sounding;strip->releaseMoved(strip->events,at,rate);continue;}
   if(strip->instrument&&strip->instrument==last.instrument){
    strip->sounding=last.sounding;strip->voicesByKey=last.voicesByKey;
    strip->releaseMoved(strip->events,at,rate);
   }
   if(last.t.sound!=strip->t.sound||strip->instrument||last.t.sample.get()!=strip->t.sample.get())continue;
   int index=0;
   for(auto& voice:last.synth.voices)if(voice.alive){
    if(voice.drum>=0&&(!strip->t.padActive(voice.drum)||last.t.pads[voice.drum]!=strip->t.pads[voice.drum]))continue;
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
 void live(int id,int note,float vel,int uid=0,Articulation art={}){
  auto* r=strip(id);if(!r||!r->t.midi()||((r->t.sound==external||r->t.sound==bankSound)&&!r->instrument))return;
  if(r->instrument)r->midiAttack(note,vel,0);
  else r->perform({0,note,vel,uid?uid:-note-1,0,0,art},rate);
 }
 void panic(int keep=0){
  for(auto& r:strips){
   if(r->t.id==keep)continue;
   r->needChase=true;
   if(r->signature)r->signature->engine.panic();
   r->synth.voices={};r->sounding={};r->voicesByKey={};r->midi.clear();if(r->instrument){r->midi.addEvent(MidiMessage::allNotesOff(1),0);r->midi.addEvent(MidiMessage::allSoundOff(1),0);}
  }
 }
 void reset(int keep=0){panic(keep);limiter.reset();master.resetStudy();for(auto& r:strips)if(r->t.id!=keep)r->reset();}
 void render(Frame start,int n,bool playing,int monitor=0,int focus=0){
  ScopedNoDenormals noDenormals;
  auto section=song.atFrame(start,rate);
  const double spb=rate*60./section.tempo,ppq=song.beatAt(start,rate);
  clock.set(rate,start,ppq,section.tempo,section.num,section.den,playing);
  clock.pos.setPpqPositionOfLastBarStart(section.startOf(section.barAt(ppq)));sum.clear();
  if(monitor){
   // Direct skips inserts. Both monitor paths skip all other channels,
   // latency compensation, returns and master effects. Exports use the full mix.
   auto* one=strip(focus);
   if(one&&one->t.sound!=group){
    one->mod.run(ppq);one->synth.bpm=section.tempo;
    one->source(song,rate,start,n,playing,clock,monitor);one->finish(nullptr,ppq,spb,n,true);
    float main=toGain(volume.load());
    for(int ch=0;ch<2;++ch)for(int i=0;i<n;++i){
     float v=one->post.getSample(ch,i)*main;mix.setSample(ch,i,std::isfinite(v)?std::clamp(v,-1.f,1.f):0.f);
    }
   }else mix.clear();
   reduction=0;peakL=mix.getMagnitude(0,0,n);peakR=mix.getMagnitude(1,0,n);return;
  }
  int deepest=0;
  for(auto& r:strips){
   r->mod.run(ppq);r->synth.bpm=section.tempo;
   if(r->t.sound!=group)r->source(song,rate,start,n,playing,clock);
   else {r->bus.clear();deepest=std::max(deepest,r->depth);}
  }
  for(auto& r:strips)if(r->t.sound!=group)r->processInserts(n,clock);
  auto route=[&](Strip& r){
   auto* dest=r.parent<0?&sum:&strips[r.parent]->bus;
   if(r.audible&&r.sendIdx>=0){
    auto& returnBus=strips[r.sendIdx]->bus;
    for(int ch=0;ch<2;++ch)r.sendScratch.copyFrom(ch,0,r.t.preSend?r.pre:r.post,ch,0,n);
    r.sendAlign.run(r.sendScratch,n);auto& tap=r.sendScratch;
    for(int ch=0;ch<2;++ch){
     float bal=std::sqrt(1-std::max(0.f,ch?-r.t.sendPan:r.t.sendPan));
     returnBus.addFrom(ch,0,tap,ch,0,n,toGain(r.t.sendDb)*bal);
    }
   }
   r.directAlign.run(r.post,n);
   if(r.audible&&r.direct)for(int ch=0;ch<2;++ch)dest->addFrom(ch,0,r.post,ch,0,n);
   r.stemAlign.run(r.post,n);
  };
  for(auto& r:strips)if(r->t.sound!=group){
   r->finish(r->keyIndex<0?nullptr:strips[r->keyIndex].get(),ppq,spb,n);route(*r);
  }
  for(int d=deepest;d>=0;--d)for(auto& r:strips)if(r->t.sound==group&&r->depth==d){
   r->bus.applyGain(0,n,toGain(r->t.trim)*(r->t.polarity?-1.f:1.f));
   r->fx.run(r->bus,r->midi,n,clock);r->finish(nullptr,ppq,spb,n);route(*r);
  }
  mod.run(ppq);master.run(sum,scratch,n,clock);
  float pan=automatedPan(balance,ppq,masterBalance.load()),masterDb=volume.load();
  for(int ch=0;ch<2;++ch){
   float p=std::sqrt(1-std::max(0.f,ch?-pan:pan));
   sum.applyGainRamp(ch,0,n,p*toGain(automatedGain(level,ppq,masterDb)),p*toGain(automatedGain(level,ppq+n/spb,masterDb)));
  }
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
