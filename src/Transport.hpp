#pragma once
#include "Engine.hpp"
#include "Audition.hpp"
namespace va {
// Each producer has its own ring. Publication never waits for a consumer.
template<class T,int N>struct Ring {
 std::array<T,N> entries{};
 std::atomic<int> read{0},write{0};
 bool push(T x){int i=write.load(),j=(i+1)%N;if(j==read.load())return false;entries[i]=x;write=j;return true;}
 bool pop(T& x){int i=read.load();if(write.load()==i)return false;x=entries[i];read=(i+1)%N;return true;}
};
#include "LiveNotes.hpp"
struct Action {
 enum Kind{on,play,stop,seek,record,panic,arpNote,pedal,trigger,resetTimes,revoice,shiftPedal};
 Kind kind;int track=0,key=0;float vel=0;double beat=0;
};
struct Take {
 int dest=0,tap=0; // 0 microphone, -1 mix, positive strip ID
 bool audio=false,pre=false,full=false;
 Buffer sound;
 vector<Event> events;
 Frame start=0,used=0;
 double rate=0,grid=0;
 void prepare(int id,bool capturesSound,double hz,int source=0,bool before=false,Frame available=32000000){
  dest=id;audio=capturesSound;tap=source;pre=before;rate=hz;used=0;full=false;
  events.clear();events.reserve(65536);
  if(audio){
   require(available>0,"Project has no room for another take");
   sound.setSize(2,int(std::min<Frame>(Frame(240.*rate),std::min<Frame>(32000000,available))));sound.clear();
  }
 }
 void put(Song& song)const{
  auto* track=song.track(dest);require(track&&track->midi()!=audio,"Take target unavailable");
  require(used>0,"Count-in cancelled");
  auto origin=song.beatAt(start,rate);
  auto& c=song.region(*track,origin,song.beatAt(start+used,rate)-origin,track->name.substring(0,120)+" take");
  if(audio){
   auto a=make_shared<Audio>();a->rate=rate;a->b.setSize(2,(int)used);
   for(int i=0;i<2;++i)a->b.copyFrom(i,0,sound,i,0,(int)used);
   a->index();c.audio=a;
  }else{
   // Pair by attack identity. Notes of the same pitch may overlap.
   std::map<int,Event> active;std::map<int,double> offsets;
   auto finish=[&](Event e,Frame end){
    if(end<=e.time)return;
    double at=song.beatAt(start+e.time,rate),length=song.beatAt(start+end,rate)-at;
    at=std::max(0.,at-origin+offsets[e.gesture]);
    song.note(c,e.key,at,length,e.vel);c.notes.back().expression=e.expression;c.len=std::max(c.len,at+length);
   };
   for(auto e:events){
    if(e.vel>0){
     active[e.uid]=e;
     if(grid>0&&!offsets.contains(e.gesture)){
      double at=song.beatAt(start+e.time,rate);
      offsets[e.gesture]=std::max(origin-at,std::round(at/grid)*grid-at);
     }
    }else if(auto it=active.find(e.uid);it!=active.end()){finish(it->second,e.time);active.erase(it);}
   }
   for(auto& [id,e]:active)finish(e,used);
   std::stable_sort(c.notes.begin(),c.notes.end(),[](const Note& a,const Note& b){return a.at<b.at||(a.at==b.at&&a.id<b.id);});
   require(!c.notes.empty(),"Empty take discarded");
   c.len=std::ceil(c.len*4)/4;
  }
 }
};
struct Transport final:AudioIODeviceCallback,MidiInputCallback {
 Audition audition;
 std::atomic<Renderer*> pending{nullptr},retired{nullptr};
 Renderer* live=nullptr;Renderer* newest=nullptr;
 // Reclamation only on the owner thread, after the callback has released a graph.
 void collect(){delete retired.exchange(nullptr);}
 void publish(unique_ptr<Renderer> r){
  collect();newest=r.get();delete pending.exchange(r.release());
 }
 ~Transport()override{delete live;delete pending.exchange(nullptr);collect();}
 Ring<Action,2048> gui,hardware;
 std::atomic_flag hardwareBusy=ATOMIC_FLAG_INIT;
 std::atomic<bool> overflow{false},lost{false},loop{true},click{false},running{false},done{false};
 std::atomic<int> selected{0},state{0},count{0},misses{0},inputCount{0};
 std::atomic<double> beat{0},hz{48000},worstMs{0};
 std::atomic<int64_t> callbacks{0}; std::atomic<float> inputPeak{0};
 std::atomic<int> lastSize{0};
 std::atomic<bool> connected{false};
 std::array<std::atomic<bool>,128> lit{};
 // Live transforms are applied once at note-on. Remember the sounding pitch
 // for sustain and note-off even if the player changes transpose mid-note.
 std::atomic<int> transpose{0},fixedVelocity{0},monitor{0},quantum{0};
 int lastMonitor=0,lastFocus=0;
 float velocity(float fallback)const{int v=fixedVelocity.load();return v?v/127.f:fallback;}
 bool keyLit(int input)const{int n=input+transpose.load();return n>=0&&n<128&&lit[n];}
 Take take;
 std::atomic<int> division{8},order{0},octaves{1};
 std::atomic<float> gate{.78f},swing{0};
 #include "Scheduler.hpp"
 Frame now=0,lead=0,leadTotal=0;
 bool moving=false,capturing=false;
 void send(Action a){if(!gui.push(a))overflow=true;}
 void note(int track,int key,float v){send({Action::on,track,key,v});}
 void go(double where){send({Action::seek,0,0,0,where});}
 void handleIncomingMidiMessage(MidiInput*,const MidiMessage& m)override{
  bool pedal=m.isController()&&m.getControllerNumber()==64;
  if(!pedal&&!m.isNoteOnOrOff()&&!m.isAllNotesOff()&&!m.isAllSoundOff())return;
  if(hardwareBusy.test_and_set()){overflow=true;return;}
  auto msg=pedal?Action{Action::pedal,0,0,m.getControllerValue()>=64?1.f:0.f}:
   m.isNoteOnOrOff()?Action{Action::on,0,m.getNoteNumber(),m.isNoteOn()?m.getFloatVelocity():0}:Action{Action::panic};
  if(!hardware.push(msg))overflow=true;
  hardwareBusy.clear();
 }
 void audioDeviceAboutToStart(AudioIODevice* d)override{
  hz=d->getCurrentSampleRate();lastSize=d->getCurrentBufferSizeSamples();inputCount=d->getActiveInputChannels().countNumberOfSetBits();connected=true;
 }
 void audioDeviceStopped()override{
  connected=false;inputCount=0;lost=true;halt();
 }
 void clearNotes(){
  if(live&&capturing)for(auto& r:runs)if(r.dest)retire(r);
  if(live)live->panic();for(auto& b:lit)b=false;
  clearRuns();

 }
 void halt(){
  if(live)live->reset();clearNotes();moving=false;lead=0;count=0;
  if(capturing){capturing=false;done=true;}state=0;running=false;
 }
 void action(Action a){
  auto& s=live->song;
  if(a.kind==Action::stop){halt();return;}
  if(a.kind==Action::panic){clearNotes();return;}
  if(a.kind==Action::seek&&!capturing){
   now=s.frame(std::max(0.,a.beat),live->rate);live->reset();clearNotes();
  }
  if(a.kind==Action::play&&!capturing){
   if(loop&&(now>=s.frame(live->cycleEnd.load(),live->rate)||now<s.frame(s.loopA,live->rate)))now=s.frame(s.loopA,live->rate);
   if(!loop&&now>=s.frame(live->playLength.load(),live->rate))now=0;
   moving=true;
  }
  if(a.kind==Action::record&&!capturing){
   take.start=now;auto current=s.atFrame(now,live->rate);
   lead=leadTotal=moving?0:(Frame)std::llround(current.bar()*live->rate*60/current.tempo);
   capturing=true;state=lead?1:2;moving=true;
  }
  if(a.kind==Action::resetTimes){resetPositions(a.key);return;}
  if(a.kind==Action::pedal||a.kind==Action::shiftPedal){pedal(a);return;}
  if(a.kind==Action::record){take.grid=options().quant?options().gridRecord:0;return;}
  if(a.kind==Action::arpNote||a.kind==Action::trigger||a.kind==Action::on||a.kind==Action::revoice)handleKey(a);
 }
 void process(const float*const* in,int inputs,float*const* out,int outputs,int total){
  for(int ch=0;ch<outputs;++ch)if(out[ch])FloatVectorOperations::clear(out[ch],total);
  if(!retired.load())if(auto* r=pending.exchange(nullptr)){
   auto* old=live;if(old){
    now=r->song.frame(old->song.beatAt(now,old->rate),r->rate);
    if(old->rate==r->rate&&old->song.uid==r->song.uid)r->carryVoices(*old,now);
   }
   live=r;retired.store(old);
  }
  if(!live||std::abs(live->rate-hz.load())>.01)return;
  int mode=monitor.load(),focus=selected.load();
  if(mode!=lastMonitor||(mode&&focus!=lastFocus)){
   // Preserve the monitored instrument across routing changes. Re-entering
   // channels chase their sustained score notes at the current transport frame.
   if(lastMonitor&&focus!=lastFocus){clearNotes();live->reset();}
   else live->reset(focus);
   lastMonitor=mode;lastFocus=focus;
   for(auto& channel:live->strips){channel->peak=0;channel->reduction=0;}
  }
  int limit=mode&&quantum.load()?std::clamp(quantum.load(),32,block):block;
  if(playMiddle.load()&4)playReading=playMiddle.exchange(playReading)&3;
  Action a;for(int i=0;i<2048&&gui.pop(a);++i)action(a);
  for(int i=0;i<2048&&hardware.pop(a);++i)action(a);
  if(overflow.exchange(false)){halt();++misses;}
  auto& s=live->song;double rate=live->rate;
  const auto end=s.frame(live->cycleEnd.load(),rate),begin=s.frame(s.loopA,rate);
  const bool cycle=loop.load();
  float high=0;
  for(int base=0;base<total;){
   int n=std::min(limit,total-base);
   if(lead)n=(int)std::min<Frame>(n,lead);
   else if(moving&&!capturing&&cycle){
    if(now>=end){now=begin;clearNotes();}
    n=(int)std::min<Frame>(n,end-now);
   }
   if(moving&&!lead)n=s.slice(now,n,rate);
   n=processRuns(n);
   if(capturing&&!lead&&take.audio)n=std::min(n,take.sound.getNumSamples()-(int)take.used);
   if(n<=0){take.full=true;halt();continue;}
   live->render(now,n,moving&&!lead,mode,focus);
   if(capturing&&!lead){
    if(take.audio){
     const Buffer* tap=nullptr;
     if(take.tap<0)tap=&live->mix;
     else if(take.tap>0)if(auto* r=live->strip(take.tap))tap=take.pre?&r->pre:&r->post;
     for(int ch=0;ch<2;++ch){
      if(tap)take.sound.copyFrom(ch,(int)take.used,*tap,ch,0,n);
      else if(!take.tap&&inputs>0&&in[std::min(ch,inputs-1)])take.sound.copyFrom(ch,(int)take.used,in[std::min(ch,inputs-1)]+base,n);
     }
    }
    take.used+=n;
   }
   if(moving&&(lead||click.load())){
    auto section=s.atFrame(now,rate);
    double interval=rate*60/section.tempo*4./section.den;
    auto at=lead?leadTotal-lead:now-std::llround(section.time*rate);
    auto index=(int64)std::floor((at+.5)/interval);
    if(lead)count=std::max(1,section.num-int(index));
    for(int i=0;i<n;++i){
     if(at+i>=std::llround((index+1)*interval))++index;
     double t=(at+i-std::llround(index*interval))/rate;
     if(t<.04){auto x=float(.17*std::sin(tau*(index%section.num?1000:1600)*t)*std::exp(-115*t));for(int c=0;c<2;++c)live->mix.addSample(c,i,x);}
    }
   }
   for(int c=0;c<std::min(outputs,2);++c)if(out[c])FloatVectorOperations::copy(out[c]+base,live->mix.getReadPointer(c),n);
   audition.mix(out,outputs,base,n);
   if(inputs&&in[0])for(int i=0;i<n;++i)high=std::max(high,std::abs(in[0][base+i]));
   if(lead){lead-=n;if(!lead){state=2;count=0;clearNotes();}}
   else if(moving){
    now+=n;
    if(capturing&&take.audio&&take.used>=take.sound.getNumSamples()){take.full=true;halt();}
    if(!capturing&&!cycle&&now>=s.frame(live->playLength.load(),rate)+2*rate)halt();
   }
   playClock+=n;
   base+=n;
  }
  inputPeak=high;beat=s.beatAt(now,rate);running=moving;
 }
 void audioDeviceIOCallbackWithContext(const float*const* in,int inputs,float*const* out,int outputs,int n,const AudioIODeviceCallbackContext&)override{
  const auto start=Time::getHighResolutionTicks();
  process(in,inputs,out,outputs,n);++callbacks;
  double ms=1000.0*Time::highResolutionTicksToSeconds(Time::getHighResolutionTicks()-start);
  if(ms>worstMs.load())worstMs=ms;if(ms>n*1000./hz.load())++misses;
 }
};
}
