#pragma once
#include "Common.hpp"

// FST 0.115 uses a GNU architecture guard for Windows pointer sizes.
namespace fst {
#if defined(_M_X64) && !defined(__x86_64__)
 #define VT_FST_X64
 #define __x86_64__ 1
#endif
#define FST_DEPRECATE_UNKNOWN(x) x [[deprecated]]
#include "../third_party/fst/fst/aeffectx.h"
#ifdef VT_FST_X64
 #undef __x86_64__
 #undef VT_FST_X64
#endif
static_assert(sizeof(VstIntPtr)==8 && offsetof(AEffect,processReplacing)==120 && offsetof(VstMidiEvent,midiData)==24);
}
namespace va {
struct ClockInfo : AudioPlayHead {
 PositionInfo pos;
 Optional<PositionInfo> getPosition() const override {return pos;}
 void set(double rate,Frame samples,double ppq,double bpm,int num,int den,bool running){
  pos.setTimeInSamples(samples);pos.setTimeInSeconds(samples/rate);pos.setPpqPosition(ppq);
  pos.setBpm(bpm);pos.setTimeSignature(TimeSignature{num,den});pos.setIsPlaying(running);
  pos.setPpqPositionOfLastBarStart(std::floor(ppq/(4.*num/den))*(4.*num/den));
 }
};
struct Processor {
 virtual ~Processor()=default;
 virtual void process(Buffer&,MidiBuffer&,int,const ClockInfo&)=0;
 virtual int count()const=0;
 virtual String label(int)const=0;
 virtual bool writable(int)const{return true;}
 virtual String parameterKey(int i)const{return String(i);}
 virtual void automate(int i,float v){write(i,v);}
 virtual float read(int)const=0;
 virtual void write(int,float)=0;
 virtual void fromPanel(int i,float v){write(i,v);}
 virtual String state()const=0;
 virtual int latency()const=0;
 virtual void reset(){}
 virtual AudioProcessorEditor* editor(){return nullptr;}
 virtual String title()const=0;
};
struct Legacy final:Processor {
 DynamicLibrary lib;
 fst::AEffect* fx=nullptr;
 fst::VstTimeInfo vt{};
 Buffer tmp{2,block};
 String name;
 // Legacy effects expose raw floats. Only their audio thread calls setParameter
 // while live. The UI coalesces rapid motion in fixed slots.
 unique_ptr<std::atomic<float>[]> pendingValues;
 std::atomic<bool> hasPending{false};
 void fromPanel(int i,float v)override{
  if(i>=0&&i<count()&&finite(v,0,1)){pendingValues[i]=v;hasPending=true;}
 }
 bool instrument=false;
 std::array<fst::VstMidiEvent,512> notes{};
 struct Packet{int n=0;intptr_t spare=0;fst::VstEvent* events[512]{};} packet;
 static fst::VstIntPtr callback(fst::AEffect* e,int op,int, fst::VstIntPtr,void* data,float){
  auto* self=e?static_cast<Legacy*>(e->user):nullptr;
  using namespace fst;
  switch(op){
   case audioMasterVersion:return 2400;
   case audioMasterGetSampleRate:return self?(int)self->vt.sampleRate:48000;
   case audioMasterGetBlockSize:return block;
   case audioMasterGetTime:return self?reinterpret_cast<intptr_t>(&self->vt):0;
   case audioMasterGetCurrentProcessLevel:return 2;
   case audioMasterGetVendorString:case audioMasterGetProductString:
    if(data)std::memcpy(data,"Vortex",7);return 1;
   case audioMasterCanDo:
    if(data && (!std::strcmp((char*)data,"sendVstEvents")||!std::strcmp((char*)data,"sendVstMidiEvent")))return 1;
  }
  return 0;
 }
 intptr_t send(int op,int index=0,intptr_t value=0,void* ptr=nullptr,float f=0)const{return fx->dispatcher(fx,op,index,value,ptr,f);}
 Legacy(File path,double rate,bool isSynth,const String& saved={}):instrument(isSynth){
  using namespace fst;
  require(path.existsAsFile() && lib.open(path.getFullPathName()),"Cannot load "+path.getFileName());
  using Entry=fst::AEffect*(*)(audioMasterCallback);
  auto entry=reinterpret_cast<Entry>(lib.getFunction("VSTPluginMain"));
  require(entry!=nullptr,"Missing VST entry");
  vt.sampleRate=rate;vt.tempo=120;vt.timeSigNumerator=4;vt.timeSigDenominator=4;
  vt.flags=kVstTempoValid|kVstTimeSigValid|kVstPpqPosValid|kVstBarsValid;
  fx=entry(&callback);
  require(fx&&fx->magic==kEffectMagic&&fx->dispatcher,"Invalid audio plug-in");
  fx->user=this;send(effOpen);
  try {
   require(fx->processReplacing && fx->numOutputs==2 && fx->numInputs>=0 && fx->numInputs<=2 &&
           fx->numParams>=0 && fx->numParams<=8192,"Requires a stereo plug-in");
   send(effSetSampleRate,0,0,nullptr,(float)rate);send(effSetBlockSize,0,block);
   char buf[256]{};send(effGetEffectName,0,0,buf);name=String::fromUTF8(buf);
   if(name.isEmpty())name=path.getFileNameWithoutExtension();
   if(saved.startsWith("c:") && (fx->flags & effFlagsProgramChunks)){
    MemoryBlock m;require(m.fromBase64Encoding(saved.substring(2))&&m.getSize()<=16*1024*1024,"Bad plugin data");
    send(effSetChunk,0,(intptr_t)m.getSize(),m.getData());
   }
   if(saved.startsWith("p:")){
    auto vs=StringArray::fromTokens(saved.substring(2),",","");
    for(int i=0;i<std::min(vs.size(),count());++i)write(i,vs[i].getFloatValue());
   }
   pendingValues=make_unique<std::atomic<float>[]>(count());
   for(int i=0;i<count();++i)pendingValues[i]=-1;
   send(effMainsChanged,0,1);send(effStartProcess);
  }catch(...){send(effClose);fx=nullptr;throw;}
 }
 ~Legacy() override{if(fx){send(fst::effStopProcess);send(fst::effMainsChanged,0,0);send(fst::effClose);fx=nullptr;}}
 String title()const override{return name;}
 int count()const override{return fx->numParams;}
 String label(int i)const override{char b[256]{};send(fst::effGetParamName,i,0,b);return String::fromUTF8(b);}
 float read(int i)const override{return i>=0&&i<count()?fx->getParameter(fx,i):0;}
 void write(int i,float v)override{if(i>=0&&i<count()&&std::isfinite(v))fx->setParameter(fx,i,jlimit(0.f,1.f,v));}
 int latency()const override{return jlimit(0,192000,fx->initialDelay);}
 String state()const override{
  if(instrument&&(fx->flags & fst::effFlagsProgramChunks)){
   void* raw=nullptr;auto n=send(fst::effGetChunk,0,0,&raw);
   if(raw&&n>0&&n<16*1024*1024)return "c:"+MemoryBlock(raw,(size_t)n).toBase64Encoding();
  }
  StringArray v;for(int i=0;i<count();++i)v.add(number(read(i),9));return "p:"+v.joinIntoString(",");
 }
 void process(Buffer& a,MidiBuffer& events,int n,const ClockInfo& c) override{
  if(hasPending.exchange(false))for(int i=0;i<count();++i){
   float v=pendingValues[i].exchange(-1.f);if(v>=0)write(i,v);
  }
  vt.samplePos=(double)*c.pos.getTimeInSamples();vt.ppqPos=*c.pos.getPpqPosition();vt.tempo=*c.pos.getBpm();
  vt.barStartPos=*c.pos.getPpqPositionOfLastBarStart();
  vt.timeSigNumerator=c.pos.getTimeSignature()->numerator;vt.timeSigDenominator=c.pos.getTimeSignature()->denominator;
  vt.flags=(vt.flags&~fst::kVstTransportPlaying)|(c.pos.getIsPlaying()?fst::kVstTransportPlaying:0);
  if(instrument){
   packet.n=0;
   for(auto m:events){
    if(m.numBytes>3||packet.n>=512)continue;
    auto& ev=notes[(size_t)packet.n];ev={};ev.type=(fst::t_fstEventType)1;ev.deltaFrames=m.samplePosition;
    ev.byteSize=sizeof(ev);std::memcpy(ev.midiData,m.data,(size_t)m.numBytes);
    packet.events[packet.n++]=reinterpret_cast<fst::VstEvent*>(&ev);
   }
   if(packet.n)send(fst::effProcessEvents,0,0,&packet);
  }
  float* in[]{a.getWritePointer(0),a.getWritePointer(1)};
  float* out[]{tmp.getWritePointer(0),tmp.getWritePointer(1)};
  tmp.clear();fx->processReplacing(fx,in,out,n);
  for(int ch=0;ch<2;++ch)a.copyFrom(ch,0,out[ch],n);
 }
};
inline PluginDescription parseDesc(const String& xml){
 auto root=parseXML(xml);PluginDescription d;require(root && d.loadFromXml(*root)&&d.pluginFormatName=="VST3","Invalid plug-in description");return d;
}
struct Native final:Processor{
 AudioPluginFormatManager formats;
 ClockInfo clock;
 unique_ptr<AudioPluginInstance> plugin;
 Native(const String& xml,double rate,const String& saved={},bool offline=false){
  formats.addFormat(make_unique<VST3PluginFormat>());
  String err;auto d=parseDesc(xml);plugin=formats.createPluginInstance(d,rate,block,err);
  require(plugin!=nullptr,err.isEmpty()?"Cannot load VST3":err);
  plugin->disableNonMainBuses();
  auto l=plugin->getBusesLayout();
  if(l.inputBuses.size())l.inputBuses.set(0,AudioChannelSet::stereo());
  if(l.outputBuses.size())l.outputBuses.set(0,AudioChannelSet::stereo());
  plugin->setBusesLayout(l);
  require(plugin->getTotalNumOutputChannels()>=1 && plugin->getTotalNumOutputChannels()<=2 && plugin->getTotalNumInputChannels()<=2,"Requires a mono or stereo main bus");
  plugin->setPlayHead(&clock);plugin->setNonRealtime(offline);
  plugin->setRateAndBufferSizeDetails(rate,block);
  if(saved.isNotEmpty()){
   MemoryBlock m;require(m.fromBase64Encoding(saved)&&m.getSize()<=16*1024*1024,"Invalid state");
   plugin->setStateInformation(m.getData(),(int)m.getSize());
  }
  plugin->prepareToPlay(rate,block);
 }
 ~Native()override{plugin->releaseResources();plugin->setPlayHead(nullptr);}
 String title()const override{return plugin->getName();}
 int count()const override{return plugin->getParameters().size();}
 bool writable(int i)const override{return plugin->getParameters()[i]->isAutomatable();}
 String parameterKey(int i)const override{
  if(auto* p=dynamic_cast<HostedAudioProcessorParameter*>(plugin->getParameters()[i]))return p->getParameterID();
  return String(i);
 }
 void automate(int i,float v)override{plugin->getParameters()[i]->setValue(v);}
 String label(int i)const override{return plugin->getParameters()[i]->getName(48);}
 float read(int i)const override{return plugin->getParameters()[i]->getValue();}
 void write(int i,float v)override{if(i>=0&&i<count()&&finite(v,0,1))plugin->getParameters()[i]->setValueNotifyingHost(v);}
 String state()const override{MemoryBlock m;plugin->getStateInformation(m);return m.toBase64Encoding();}
 int latency()const override{return jlimit(0,192000,plugin->getLatencySamples());}
 AudioProcessorEditor* editor()override{return plugin->createEditorIfNeeded();}
 void process(Buffer& a,MidiBuffer& events,int n,const ClockInfo& c)override{
  clock.pos=c.pos;Buffer view(a.getArrayOfWritePointers(),std::max(plugin->getTotalNumOutputChannels(),plugin->getTotalNumInputChannels()),n);plugin->processBlock(view,events);
  if(plugin->getTotalNumOutputChannels()==1)a.copyFrom(1,0,a,0,0,n);
 }
};
inline int probe(const File& file,const File& dest){
 if(!file.hasFileExtension("vst3"))return 2;
 VST3PluginFormat fmt;OwnedArray<PluginDescription> list;
 fmt.findAllTypesForFile(list,file.getFullPathName());
 XmlElement xml("plugins");
 for(auto* desc:list)xml.addChildElement(desc->createXml().release());
 return !list.isEmpty()&&xml.writeTo(dest)?0:3;
}
}
