#pragma once
#include "Engine.hpp"
#include <condition_variable>
#include <mutex>
namespace va {
// One decoder produces stereo blocks. The callback copies from this fixed
// ring after capture and the master bus. A new ticket invalidates stale audio.
class Audition {
 static constexpr int chunk=1024,capacity=48;
 struct Page {
  uint64_t ticket=0;int frames=0;Frame start=0,length=0;
  float data[2][chunk]{};
 };
 struct Request {
  uint64_t id=0;File file;SoundChoice patch;double rate=48000;
 };
 unique_ptr<Page[]> pages=std::make_unique<Page[]>(capacity);
 std::atomic<int> readPos{0},writePos{0};
 std::atomic<uint64_t> wanted{0};
 std::atomic<float> position{0};
 int consumed=0;
 uint64_t serial=0;
 std::mutex lock;
 std::condition_variable cv;
 Request pending;
 bool quit=false;
 String issue;
 std::thread decoder;
 void run(){
  for(;;){
   Request job;
   {
    std::unique_lock guard(lock);
    cv.wait(guard,[&]{return quit||pending.id!=0;});
    if(quit)return;
    job=pending;pending={};
   }
   if(wanted.load()!=job.id)continue;
   try{stream(job);}
   catch(const std::exception& e){
    std::lock_guard guard(lock);auto expected=job.id;
    if(wanted.compare_exchange_strong(expected,0))issue=String::fromUTF8(e.what());
   }
  }
 }
 void stream(const Request& req){
  const auto rate=req.rate;
  require(finite(rate,8000,384000),"Choose an audio output first");
  AudioFormatManager formats;unique_ptr<AudioFormatReader> reader;
  unique_ptr<LibraryVoice> voice;unique_ptr<Renderer> score;
  Buffer scratch(2,block),source;
  ClockInfo clock;MidiBuffer midi;
  Frame length=0;double ratio=1;
  int key=60;
  if(req.patch.path.isNotEmpty()||req.file.hasFileExtension("sf2;sfz")){
   Track instrument;instrument.program=req.patch.program;instrument.patchName=req.patch.name;instrument.soundFile=req.patch.path;
   voice=make_unique<LibraryVoice>(instrument,rate,true,req.file);
   auto title=req.patch.name.isEmpty()?req.file.getFileName():req.patch.name;
   if(req.patch.family=="Drum kits"||req.patch.family=="Salamander")key=36;
   if(title.containsIgnoreCase("bass")||title.containsIgnoreCase("cello")||title.containsIgnoreCase("tuba"))key=48;
   if(title.containsIgnoreCase("piccolo"))key=84;
   if(req.patch.family=="Salamander"){
    if(title=="snare")key=38;else if(title=="hihat")key=42;else if(title=="ride")key=51;
    else if(title=="crashesFX")key=49;else if(title=="hitom")key=50;else if(title=="lotom")key=41;
   }
   if(voice->player){
    auto* synth=voice->player.get();
    int closest=-1;
    for(unsigned i=0;i<sfizz_get_num_key_labels(synth);++i){
     auto p=sfizz_get_key_label_number(synth,int(i));
     if(p>=0&&p<128&&(closest<0||std::abs(p-key)<std::abs(closest-key)))closest=p;
    }
    if(closest>=0)key=closest;
   }
   length=Frame(rate*1.95);
  }else if(req.file.hasFileExtension("mid;midi")){
   Song demo;demo.limit=false;importMidi(demo,req.file,0);
   length=demo.frame(demo.length(),rate)+Frame(rate*.35);
   score=make_unique<Renderer>(demo,rate,Catalog{},true);
  }else{
   formats.registerBasicFormats();reader.reset(formats.createReaderFor(req.file));
   if(!reader)if(auto stream=req.file.createInputStream())reader.reset(formats.createReaderFor(std::move(stream)));
   require(reader&&reader->lengthInSamples>0&&reader->lengthInSamples<(Frame(1)<<44)&&
    finite(reader->sampleRate,8000,384000)&&reader->numChannels>0,"Could not decode this audio file");
   ratio=reader->sampleRate/rate;length=std::max<Frame>(1,Frame(std::ceil(reader->lengthInSamples/ratio)));
   source.setSize(2,int(std::ceil(chunk*ratio))+3);
  }
  for(Frame at=0;at<length&&wanted.load()==req.id;){
   int w=writePos.load(),next=(w+1)%capacity;
   if(next==readPos.load()){
    std::unique_lock guard(lock);
    cv.wait_for(guard,std::chrono::milliseconds(4),[&]{return quit||wanted.load()!=req.id;});
    continue;
   }
   auto& dst=pages[w];dst.ticket=req.id;dst.start=at;dst.length=length;
   dst.frames=int(std::min<Frame>(chunk,length-at));
   if(reader){
    Frame first=Frame(std::floor(at*ratio));
    int count=std::min(source.getNumSamples(),int(std::floor((at+dst.frames-1)*ratio)-first)+2);
    source.clear();
    require(reader->read(&source,0,count,first,true,true),"Preview read failed");
    for(int c=0;c<2;++c){
     auto* x=source.getReadPointer(reader->numChannels<2?0:c);
     for(int i=0;i<dst.frames;++i){
      double sample=(at+i)*ratio-first;int k=int(sample);
      dst.data[c][i]=x[k]+float(sample-k)*(x[k+1]-x[k]);
     }
    }
   }else{
    for(int offset=0;offset<dst.frames;offset+=block){
     auto frame=at+offset;int n=std::min(block,dst.frames-offset);
     if(score)score->render(frame,n,true);
     else{
      scratch.clear();midi.clear();
      if(!frame)midi.addEvent(MidiMessage::noteOn(1,key,.88f),0);
      Frame tail=Frame(rate*.96);
      if(frame<=tail&&tail<frame+n)midi.addEvent(MidiMessage::noteOff(1,key),int(tail-frame));
      voice->process(scratch,midi,n,clock);
     }
     auto& src=score?score->mix:scratch;
     for(int c=0;c<2;++c)FloatVectorOperations::copy(dst.data[c]+offset,src.getReadPointer(c),n);
    }
   }
   at+=dst.frames;
   if(wanted.load()==req.id)writePos.store(next);
  }
 }
 void begin(Request req){
  std::lock_guard guard(lock);
  if(!decoder.joinable())decoder=std::thread([this]{run();});
  req.id=++serial;issue.clear();pending=std::move(req);position=0;wanted=pending.id;cv.notify_one();
 }
public:
 std::atomic<float> level{.63f};
 ~Audition(){
  {std::lock_guard guard(lock);quit=true;wanted=0;}
  cv.notify_one();if(decoder.joinable())decoder.join();
 }
 void play(File file,double hz){begin({0,file,{},hz});}
 void play(SoundChoice patch,double hz){begin({0,{},patch,hz});}
 void stop(){wanted=0;position=0;cv.notify_one();}
 bool active()const{return wanted.load()!=0;}
 float progress()const{return position.load();}
 String error(){std::lock_guard guard(lock);return issue;}
 // No decoding, allocation, mutex or notification from the audio callback.
 void mix(float*const* out,int channels,int base,int count){
  const int end=writePos.load();const auto id=wanted.load();
  int pos=readPos.load();
  if(!id){consumed=0;if(pos!=end)readPos.store(end);return;}
  float gain=level.load();
  for(int done=0;done<count&&pos!=end;){
   auto& page=pages[pos];
   if(page.ticket==id){
    int n=std::min(count-done,page.frames-consumed);
    for(int c=0;c<std::min(2,channels);++c)if(out[c]){
     auto* target=out[c]+base+done;
     for(int i=0;i<n;++i){
      float sample=page.data[c][consumed+i]*gain;
      if(std::isfinite(sample))target[i]=std::clamp(target[i]+sample,-1.f,1.f);
     }
    }
    done+=n;consumed+=n;
    position.store(float(double(page.start+consumed)/page.length));
    if(consumed<page.frames)break;
    if(page.start+page.frames==page.length){auto expected=id;wanted.compare_exchange_strong(expected,0);}
   }
   pos=(pos+1)%capacity;consumed=0;readPos.store(pos);
  }
 }
};
}
