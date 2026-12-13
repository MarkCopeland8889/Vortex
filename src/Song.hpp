#pragma once
#include "Plugins.hpp"
namespace va {

struct BankEntry {const char* group;const char* name;const char* sha;};
inline constexpr BankEntry bank[]={
#include "Effects.inc"
};
static_assert(std::size(bank)==100);
inline const BankEntry* knownFX(const String& name){
 for(auto& z:bank) if(name==z.name)return &z;
 return nullptr;
}
inline File effectFile(const String& name){
 auto z=knownFX(name);require(z,"Unknown processor "+name);
 auto f=bankPath().getChildFile(name+"64.dll");
 require(f.existsAsFile()&&SHA256(f).toHexString().equalsIgnoreCase(z->sha),"Missing or changed effect: "+name);
 return f;
}

struct Audio {
 Buffer b;
 double rate=48000;
 String key=Uuid().toString();
 // Display peaks, with separate source samples for audio.
 vector<float> peaks;
 double seconds()const{return b.getNumSamples()/rate;}
 void index(){
  peaks.clear();
  for(int i=0;i<b.getNumSamples();i+=128){
   float peak=b.getMagnitude(i,std::min(128,b.getNumSamples()-i));
   require(finite(peak,0,128),"Invalid samples in audio");
   peaks.push_back(peak);
  }
 }
};
inline shared_ptr<Audio> readSound(const File& path){
 AudioFormatManager fm;fm.registerBasicFormats();
 unique_ptr<AudioFormatReader> r(fm.createReaderFor(path));
 require(r && r->lengthInSamples>0 && r->lengthInSamples<=48000000 && r->numChannels>0 && r->numChannels<=2 && finite(r->sampleRate,8000,384000),"Choose a mono or stereo file, up to 48 million frames");
 auto a=make_shared<Audio>();a->rate=r->sampleRate;
 a->b.setSize(2,(int)r->lengthInSamples);
 require(r->read(&a->b,0,a->b.getNumSamples(),0,true,true),"Audio decode failed");
 if(r->numChannels==1)a->b.copyFrom(1,0,a->b,0,0,a->b.getNumSamples());
 a->index();return a;
}
inline unique_ptr<AudioFormatWriter> soundWriter(File dest,double rate,int bits=24,bool flac=false){
 std::unique_ptr<OutputStream> stream=dest.createOutputStream();
 require(stream!=nullptr && stream->getPosition()==0,"Could not create audio file");
 auto options=AudioFormatWriterOptions{}.withSampleRate(rate).withNumChannels(2).withBitsPerSample(bits);
 auto w=flac?FlacAudioFormat{}.createWriterFor(stream,options):WavAudioFormat{}.createWriterFor(stream,options);
 require(!!w,"Unsupported audio format");return w;
}
inline void saveAudio(const Audio& a,File dest){
 TemporaryFile tmp(dest);
 {auto w=soundWriter(tmp.getFile(),a.rate,32);require(w->writeFromAudioSampleBuffer(a.b,0,a.b.getNumSamples()),"Audio write failed");}
 require(tmp.overwriteTargetFileWithTemporary(),"Unable to commit audio");
}
struct Note {int pitch=60; double at=0,len=.5;float vel=.8f;Id id=0;};
struct Point {double at;float db;};
struct Region {
 Id id=0; String name; double at=0,len=4;
 vector<Note> notes;
 shared_ptr<Audio> audio;
 double offset=0;bool reverse=false; float gain=1;double fadeIn=0,fadeOut=0;
 double end()const{return at+len;}
};
struct Fx {String name;String state;bool bypass=false; Id id=0;};
enum Sound {keys,bass,pad,pluck,lead,kick,snare,hats,wave,sampler,kit,external,group};
inline const StringArray sounds{"Velvet keys","Sub bass","Halo pad","Glass pluck","Saw lead","Kick","Snare","Hi-hat","Audio","Sampler","Drum kit","VST3","Group"};
inline const uint32 palette[]={0xffad96ff,0xff52ccba,0xff669ff0,0xfff6ae65,0xffec859b,0xff75bcf6,0xff9ed57c,0xffd88bdf,0xff7891ef,0xffc49cff};
struct Track {
 Id id=0;String name;int colour=0,sound=keys,parent=0;
 float db=-5,pan=0,tone=.65f,attack=.008f,release=.32f,detune=.09f,blend=.25f,sub=.15f;
 bool mute=false,solo=false,ghost=false,polarity=false,postKey=false,preSend=false;
 float trim=0,sendDb=-12,sendPan=0;int sendBus=0;
 int side=0;float keyGain=17,relMs=120;
 shared_ptr<Audio> sample;int root=60;
 vector<Region> clips; vector<Fx> inserts;vector<Point> curve;
 String instrument,voiceState;
 bool midi()const{return sound!=wave&&sound!=group;}
 Region* clip(int idToFind){for(auto& c:clips)if(c.id==idToFind)return &c;return nullptr;}
 void preset(int type){
  sound=type;attack=.006f;release=.22f;tone=.68f;blend=.24f;sub=.1f;detune=.06f;
  if(type==pad){attack=.16f;release=.6f;tone=.43f;blend=.52f;detune=.12f;}
  if(type==bass){attack=.004f;release=.08f;tone=.36f;sub=.52f;detune=0;}
  if(type==pluck){attack=.002f;release=.12f;tone=.78f;blend=.46f;}
  if(type==lead){blend=.5f;detune=.09f;tone=.6f;}
 }
};
struct Song {
 String uid=Uuid().toString(),name="Untitled";
 int next=1,num=4,den=4,key=0;bool minor=false;
 double bpm=96,loopA=0,loopB=32;
 float master=-2,ceiling=-1,drive=0; bool limit=true;
 vector<Track> tracks;vector<Fx> inserts;
 double bar()const{return num*4./den;}
 double spb(double rate)const{return rate*60./bpm;}
 Frame frame(double beat,double rate)const{return (Frame)std::llround(beat*spb(rate));}
 double length()const{double n=bar();for(auto& t:tracks)for(auto& c:t.clips)n=std::max(n,c.end());return n;}
 int index(int id)const{for(int i=0;i<(int)tracks.size();++i)if(tracks[i].id==id)return i;return -1;}
 Track* track(int id){int i=index(id);return i<0?nullptr:&tracks[i];}
 Track& add(int type,String label={}){
  Track t;t.id=next++;t.preset(type);t.name=label.isEmpty()?sounds[type]:label;
  t.colour=(int)tracks.size()%10;tracks.push_back(t);return tracks.back();
 }
 Region& region(Track& t,double at,double len,String name){
  Region r;r.id=next++;r.at=at;r.len=len;r.name=name;t.clips.push_back(r);return t.clips.back();
 }
 void note(Region& c,int p,double at,double len,float vel=.8f){c.notes.push_back({p,at,len,vel,next++});}
 void ids(Region& c){c.id=next++;for(auto& n:c.notes)n.id=next++;}
 void split(Track& t,int id,double beat){
  auto* c=t.clip(id);require(c&&beat>c->at+.0001&&beat<c->end()-.0001,"Position the playhead inside the region");
  auto b=*c;double cut=beat-c->at;b.at=beat;b.len-=cut;c->len=cut;
  if(b.audio){if(b.reverse)c->offset+=b.len*60/bpm;else b.offset+=cut*60/bpm;b.fadeIn=c->fadeOut=0;}
  c->notes.clear();auto old=b.notes;b.notes.clear();
  for(auto n:old){
   if(n.at<cut){auto left=n;left.len=std::min(left.len,cut-n.at);if(left.len>.00001)c->notes.push_back(left);}
   if(n.at+n.len>cut){if(n.at<cut)n.len-=cut-n.at;n.at=std::max(0.,n.at-cut);if(n.len>.00001)b.notes.push_back(n);}
  }
  ids(b);t.clips.push_back(b);
 }
 void tempo(double v){
  for(auto& t:tracks)for(auto& c:t.clips)if(c.audio)c.len*=v/bpm;
  bpm=v;
 }
 void validate()const;
};
inline bool guid(const String& s){return s.length()==32 && s.containsOnly("0123456789abcdefABCDEF");}
inline bool pluginKey(String s){return s.startsWith("v3-")&&guid(s.substring(3));}
inline void Song::validate()const{
 require(guid(uid)&&name.isNotEmpty()&&name.length()<=150&&next>0&&next<1000000000,"Invalid project identity");
 require(finite(bpm,30,300)&&num>=1&&num<=16&&(den==2||den==4||den==8||den==16)&&key>=0&&key<12&&finite(loopA,0,100000)&&finite(loopB,loopA+.0625,100010),"Invalid tempo, cycle or meter");
 require(finite(master,-72,12)&&finite(ceiling,-18,0)&&finite(drive,0,24)&&tracks.size()<=maxTracks,"Invalid master");
 std::set<int> ids;auto checkId=[&](int x){require(x>0&&x<next&&ids.insert(x).second,"Duplicate or invalid ID");};
 auto checkFX=[&](auto& chain){require(chain.size()<=12,"Maximum 12 effects per strip");for(auto& fx:chain){
  checkId(fx.id);require((knownFX(fx.name)||pluginKey(fx.name))&&fx.state.length()<=8000000,"Invalid insert");
  if(knownFX(fx.name))require(fx.state.isEmpty()||(fx.state.startsWith("p:")&&fx.state.length()<8192&&fx.state.substring(2).containsOnly("0123456789.,-")),"Unsupported effect state");
 }};
 checkFX(inserts);
 for(auto& t:tracks){
  checkId(t.id);checkFX(t.inserts);
  require(t.name.isNotEmpty()&&t.name.length()<=128&&t.colour>=0&&t.colour<10&&t.sound>=keys&&t.sound<=group&&t.root>=0&&t.root<=127&&
   (t.sound!=external||pluginKey(t.instrument))&&t.voiceState.length()<=8000000,"Invalid track");
  require(finite(t.db,-72,12)&&finite(t.pan,-1,1)&&finite(t.tone,0,1)&&finite(t.attack,0,4)&&finite(t.release,0,8)&&finite(t.detune,0,2)&&finite(t.blend,0,1)&&finite(t.sub,0,1)&&finite(t.keyGain,0,36)&&finite(t.relMs,1,2000),"Invalid channel setting");
  require(finite(t.trim,-24,24)&&finite(t.sendDb,-72,12)&&finite(t.sendPan,-1,1),"Invalid channel trim or send");
  if(t.sendBus)require(t.sound!=group&&index(t.sendBus)>=0&&tracks[index(t.sendBus)].sound==group&&t.parent!=t.sendBus,"Choose a separate group as the return");
  if(t.side)require(index(t.side)>=0&&t.id!=t.side&&tracks[index(t.side)].sound!=group&&t.sound!=group,"Invalid key source");
  int p=t.parent;for(int depth=0;p;++depth){
   int i=index(p);require(i>=0&&tracks[i].sound==group&&depth<8&&p!=t.id,"Invalid or cyclic group");p=tracks[i].parent;
  }
  double last=-1;for(auto v:t.curve){require(finite(v.at,0,100000)&&v.at>last&&finite(v.db,-72,12),"Invalid automation");last=v.at;}
  for(auto& c:t.clips){
   checkId(c.id);require(t.sound!=group && (bool)c.audio==(t.sound==wave)&&c.name.length()<=128&&finite(c.at,0,100000)&&finite(c.len,.00001,100000)&&finite(c.offset,0,10000)&&finite(c.fadeIn,0,10000)&&finite(c.fadeOut,0,10000)&&finite(c.gain,0,100),"Invalid region");
   if(c.audio)require(c.notes.empty()&&c.offset+c.len*60/bpm<c.audio->seconds()+.001,"Region exceeds source");
   for(auto n:c.notes){checkId(n.id);require(n.pitch>=0&&n.pitch<128&&finite(n.vel,0,1)&&finite(n.at,0,c.len)&&finite(n.len,.000001,100000)&&n.at+n.len<=c.len+.00001,"Note outside region");}
  }
 }
 require(ids.size()<250000,"Session too large");
}
inline Song example(){
 Song s;s.name="Violet Hours";s.bpm=104;s.minor=true;s.key=9;
 const int chords[][4]={{57,60,64,67},{53,57,60,64},{48,55,59,64},{55,59,62,69}};
 const int types[]={keys,bass,pluck,pad,kick,snare,hats};
 const char* labels[]={"Velvet keys","Sub bass","Glass pluck","Slow strings","Kick","Rim & snare","Closed hats"};
 for(int i=0;i<7;++i){
  auto& t=s.add(types[i],labels[i]);t.db=std::array<float,7>{-4,-3,-8,-12,-4,-9,-13}[i];t.pan=i==2?.22f:i==3?-.24f:0;
  for(int k=0;k<4;++k){
   if((i==2&&k==0)||(i==3&&k==2)||(i==6&&k==0))continue;
   auto& c=s.region(t,8*k,8,StringArray{"Chords","Pulse","Answer","Air","Four on floor","Backbeat","Offbeats"}[i]+String(k%2?" B":" A"));
   for(int m=0;m<2;++m){
    auto& q=chords[(2*k+m)%4];double x=m*4;
    if(i==0)for(int j=0;j<4;++j){s.note(c,q[j],x+j*.018,1.65,.74f);s.note(c,q[j],x+2.5+j*.014,1.1,.63f);}
    if(i==1){s.note(c,q[0]-12,x,1.35);s.note(c,q[0]-12,x+1.5,.45);s.note(c,q[0],x+2.75,.4,.6f);s.note(c,q[0]-12,x+3.5,.42);}
    if(i==2)for(int j=0;j<8;++j)if(j!=3&&j!=6)s.note(c,q[(j+k)%4]+12,x+j*.5,.34,.57f+.1f*(j%3));
    if(i==3)for(int j=0;j<4;++j)s.note(c,q[j]+12,x,3.85,.61f);
    if(i==4)for(int j=0;j<4;++j)s.note(c,36,x+j,.45,.93f);
    if(i==5)for(int j:{1,3})s.note(c,38,x+j,.32,.82f);
    if(i==6)for(int j=0;j<8;++j)s.note(c,42,x+j*.5,.15,j%2?.75f:.38f);
   }
  }
 }
 s.tracks[1].side=s.tracks[4].id;s.validate();return s;
}
}
