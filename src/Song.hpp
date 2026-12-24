#pragma once
#include "SpectralFX.hpp"
#include "../singularity/Session.hpp"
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
 // Accessed only during document I/O on the owning thread. PCM stays immutable.
 String archiveHash;
 std::map<String,std::pair<Time,int64_t>> verified;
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
struct Articulation {
 int root=60,role=0,rank=0,count=1,order=0,pass=0;
};
inline const vector<sg::Sound>& signatureSounds(){static const auto data=sg::factory();return data;}
struct Note {int pitch=60; double at=0,len=.5;float vel=.8f;Id id=0,tie=0;Articulation expression{};};
struct Point {double at;float db;float bend=0;};
struct Envelope {
 String target,name;
 vector<Point> points;
 bool enabled=true;
 int shape=0; // 0 linear, 1 step, 2 smooth
 float at(double position,float fallback=0) const{
  if(!enabled||points.empty())return fallback;
  auto it=std::upper_bound(points.begin(),points.end(),position,[](double x,Point p){return x<p.at;});
  if(it==points.begin())return it->db;
  auto left=it-1;if(it==points.end()||shape==1)return left->db;
  double u=(position-left->at)/(it->at-left->at);
  if(left->bend!=0)u+=left->bend*u*(1.-u);
  else if(shape==2)u=u*u*(3.-2.*u);
  return left->db+float(u)*(it->db-left->db);
 }
 void insert(double x,float v){
  std::erase_if(points,[&](Point p){return std::abs(x-p.at)<.000001;});
  auto it=std::lower_bound(points.begin(),points.end(),x,[](Point p,double v){return p.at<v;});
  points.insert(it,{x,v});
 }
};
struct Automation {
 vector<Envelope> lanes;
 Envelope* find(const String& target){for(auto& a:lanes)if(a.target==target)return &a;return nullptr;}
 Envelope& get(String target,String name){
  if(auto* a=find(target))return *a;
  lanes.push_back({target,name});return lanes.back();
 }
 void check()const{
  std::set<String> ids;require(lanes.size()<=2048,"Too many automation lanes");
  for(auto& l:lanes){
   require(l.target.isNotEmpty()&&l.target.length()<256&&l.name.length()<=240&&ids.insert(l.target).second&&l.shape>=0&&l.shape<=2,"Invalid automation target");
   double last=-1;
   for(auto p:l.points){require(finite(p.at,0,100000)&&p.at>last&&finite(p.db,0,1)&&finite(p.bend,-1,1),"Invalid automation point");last=p.at;}
  }
 }
};
struct Region {
 Id id=0; String name; double at=0,len=4;
 vector<Note> notes;
 shared_ptr<Audio> audio;
 double offset=0;bool reverse=false; float gain=1;double fadeIn=0,fadeOut=0;
 double end()const{return at+len;}
 // Keep the original event intact. All renderers and MIDI export use the
 // intersection of that event with the region's half-open playback interval.
 bool audiblePart(Note& n)const{
  auto stop=std::min(len,n.at+n.len);
  n.at=std::max(0.,n.at);n.len=stop-n.at;
  return n.len>1.e-10;
 }
 std::pair<double,double> noteExtent()const{
  double left=0,right=len;
  for(auto& n:notes){left=std::min(left,n.at);right=std::max(right,n.at+n.len);}
  return {left,right};
 }
};
struct Fx {
 String name;String state;bool bypass=false;Id id=0;
 // The VST3 component may serialize one block behind its controller.
 // Remember manual panel values by stable parameter ID over the opaque preset.
 std::map<String,float> settings;
};
enum Sound {keys,bass,pad,pluck,lead,kick,snare,hats,wave,sampler,kit,external,group,bankSound,singularity};
inline const StringArray sounds{"Velvet keys","Sub bass","Halo pad","Glass pluck","Saw lead","Kick","Snare","Hi-hat","Audio","Sampler","Sampler Pad","VST3","Group","Sound library...","VORTEX Singularity"};
inline const uint32 palette[]={0xffad96ff,0xff52ccba,0xff669ff0,0xfff6ae65,0xffec859b,0xff75bcf6,0xff9ed57c,0xffd88bdf,0xff7891ef,0xffc49cff};
struct Patch {
 const char* name;
 int kind,a,b,shift;
 float mix,tuning,low,noise,hue,peak,env,move,rise,fall,hold,tail;
};
// Each row is an original voicing of the two-oscillator instrument.
inline constexpr Patch patches[]{
 {"Moss electric",keys,1,1,19,.23f,.06f,.04f,.001f,.49f,.15f,.21f,.04f,.004f,.56f,.60f,.48f},
 {"Celeste",keys,1,2,24,.38f,.10f,0,0,.78f,.08f,.15f,0,.002f,.44f,.23f,.76f},
 {"Morning organ",keys,1,1,12,.38f,0,.17f,0,.68f,.1f,0,.012f,.015f,.08f,.99f,.12f},
 {"Tape room",keys,2,1,7,.22f,.16f,.18f,.024f,.38f,.05f,.11f,.11f,.067f,.66f,.67f,.48f},
 {"Dark upright",keys,2,1,12,.16f,0,.08f,.01f,.25f,.05f,.38f,0,.008f,.44f,.48f,.26f},
 {"Half light",keys,1,4,12,.16f,.05f,.05f,.012f,.35f,.22f,.2f,.13f,.06f,.43f,.7f,.62f},
 {"Foundation",bass,1,2,0,.16f,0,.46f,0,.19f,.1f,.06f,0,.006f,.15f,.82f,.14f},
 {"Low brass",bass,3,4,0,.36f,.055f,.31f,.01f,.21f,.18f,.27f,.04f,.025f,.25f,.69f,.2f},
 {"Elastic pulse",bass,5,3,12,.24f,0,.39f,0,.17f,.47f,.57f,0,.002f,.22f,.48f,.09f},
 {"Night train",bass,3,1,0,.67f,.04f,.2f,.014f,.19f,.15f,.4f,0,.007f,.34f,.68f,.1f},
 {"House square",bass,4,2,-12,.26f,.025f,.09f,0,.22f,.35f,.25f,0,.004f,.13f,.58f,.1f},
 {"Tidal",pad,3,3,0,.51f,.14f,.1f,.018f,.44f,.16f,.04f,.21f,.52f,1.2f,.77f,1.8f},
 {"Warm film",pad,2,3,12,.27f,.085f,.28f,.04f,.39f,.22f,.12f,.095f,.21f,.48f,.84f,1.28f},
 {"Suspended fifth",pad,3,2,7,.46f,.09f,.13f,.005f,.53f,.31f,.08f,.19f,.37f,1.74f,.83f,2.5f},
 {"Dune",pad,5,2,0,.67f,.11f,.29f,.025f,.28f,.28f,.19f,.10f,.33f,.68f,.72f,1.35f},
 {"Frosted air",pad,1,3,19,.28f,.09f,.10f,.11f,.65f,.35f,-.23f,.24f,.71f,2.4f,.83f,2.6f},
 {"Copper",pluck,3,2,12,.56f,.024f,.18f,.016f,.29f,.4f,.64f,0,.003f,.14f,.52f,.22f},
 {"Thumb piano",pluck,1,2,19,.38f,.05f,.1f,.009f,.58f,.24f,.16f,.04f,.001f,.2f,.65f,.45f},
 {"Paper reed",pluck,5,1,12,.45f,.09f,.24f,.084f,.38f,.2f,.38f,0,.003f,.17f,.72f,.38f},
 {"Hollow bell",pluck,1,1,24,.32f,.09f,.15f,0,.75f,.09f,0,0,.002f,.56f,.88f,.61f},
 {"Wide wire",lead,3,3,0,.48f,.15f,.04f,0,.61f,.17f,.15f,.03f,.011f,.36f,.83f,.32f},
 {"Flute",lead,1,2,12,.14f,.02f,.03f,.06f,.58f,.27f,.04f,.09f,.052f,.2f,.68f,.16f},
 {"Arcade",lead,4,5,12,.3f,.035f,.15f,0,.78f,.13f,.03f,0,.002f,.12f,.71f,.08f},
 {"Velour",lead,2,5,7,.19f,.12f,.11f,.003f,.42f,.31f,.25f,.09f,.05f,.21f,.69f,.32f}
};
inline const StringArray padLabels{"Kick","Rim","Snare","Clap","Snare 2","Low tom","Closed hat","Mid tom","Pedal","High tom","Open hat","Conga","Clave","Crash","Shaker","Ride"};
#include "Programs.hpp"
struct Track {
 shared_ptr<const sg::Sound> signature;
 Id id=0;String name;int colour=0,sound=keys,parent=0;
 float db=0,pan=0,tone=.65f,attack=.008f,release=.32f,detune=.09f,blend=.25f,sub=.15f;
 bool mute=false,solo=false,ghost=false,polarity=false,postKey=false,preSend=false;
 float trim=0,sendDb=-12,sendPan=0;int sendBus=0;
 int oscA=0,oscB=0,interval=0,mode=0;
 float noise=0,resonance=0,env=0,wobble=0,width=.32f,decay=.4f,sustain=1,drive=0;
 String patchName;
 int side=0;float keyGain=17,relMs=120;
 shared_ptr<Audio> sample;int root=60;
 std::array<shared_ptr<Audio>,36> pads{};
 int padSide=4;bool factory=true,unpitched=false;
 std::array<PadSettings,36> padState{};
 bool pitched()const{return midi()&&!unpitched&&sound!=kit&&!(sound>=kick&&sound<=hats)&&!(sound==bankSound&&soundFile.startsWith("Salamander/"));}
 bool padActive(int i)const{return visiblePad(i,padSide)&&!padState[i].mute&&(pads[i]||(factory&&i<16));}
 std::array<String,36> padNames{};
 vector<Region> clips; vector<Fx> inserts;vector<Point> curve;
 String instrument,voiceState,soundFile;
 int program=0;
 Automation lanes;
 bool midi()const{return sound!=wave&&sound!=group;}
 Region* clip(int idToFind){for(auto& c:clips)if(c.id==idToFind)return &c;return nullptr;}
 void setSignature(const sg::Sound& value){
  signature=make_shared<const sg::Sound>(value);patchName=String(value.name).substring(0,128);
 }
 void preset(int type){
  signature.reset();
  oscA=oscB=interval=mode=0;patchName={};noise=resonance=env=wobble=drive=0;width=.32f;decay=.4f;sustain=1;
  unpitched=false;sound=type;attack=.006f;release=.22f;tone=.68f;blend=.24f;sub=.1f;detune=.06f;
  if(type==singularity)setSignature(signatureSounds().front());
  if(type==pad){attack=.16f;release=.6f;tone=.43f;blend=.52f;detune=.12f;}
  if(type==bass){attack=.004f;release=.08f;tone=.36f;sub=.52f;detune=0;}
  if(type==pluck){attack=.002f;release=.12f;tone=.78f;blend=.46f;}
  if(type==lead){blend=.5f;detune=.09f;tone=.6f;}
 }
 void loadPatch(const Patch& p){
  preset(p.kind);patchName=p.name;oscA=p.a;oscB=p.b;interval=p.shift;
  blend=p.mix;detune=p.tuning;sub=p.low;noise=p.noise;tone=p.hue;resonance=p.peak;
  env=p.env;wobble=p.move;attack=p.rise;decay=p.fall;sustain=p.hold;release=p.tail;
 }
};
struct Section {
 int measure=0;double tempo=120;int num=4,den=4;double at=0,time=0;
 double bar()const{return num*4./den;}
 double beatAt(double seconds)const{return at+(seconds-time)*tempo/60.;}
 double timeAt(double beat)const{return time+(beat-at)*60./tempo;}
 int barAt(double beat)const{return measure+std::max(0,(int)std::floor((beat-at+.0000001)/bar()));}
 double startOf(int i)const{return at+(i-measure)*bar();}
};
struct PluginIdentity {
 String id,name,maker;int uid=0;bool instrument=false;
};
struct Song {
 int pitchShift=0,presetKind=0;
 Generator generator;
 vector<shared_ptr<Song>> saved;
 int pitchFor(const Track& t,int pitch)const{return pitch+(t.pitched()?pitchShift:0);}
 vector<PluginIdentity> plugins; // descriptive identity only, never a module path
 String uid=Uuid().toString(),name="Untitled";
 int next=1,num=4,den=4,key=0;bool minor=false;
 double bpm=96,loopA=0,loopB=32;
 bool fixedCycle=false;
 void extendCycle(double beat){if(!fixedCycle&&loopA==0)loopB=std::max(loopB,beat);}
 Automation lanes;float masterPan=0;
 float master=0,ceiling=-1,drive=0; bool limit=true;
 vector<Track> tracks;vector<Fx> inserts;
 vector<Section> sections;
 Section origin()const{return {0,bpm,num,den};}
 template<class T>Section lookup(double value,T coordinate)const{
  const auto it=std::upper_bound(sections.begin(),sections.end(),value,[&](double v,const Section& x){return v<coordinate(x);});
  return it==sections.begin()?origin():*(it-1);
 }
 Section atBeat(double b)const{return lookup(b,[](auto& p){return p.at;});}
 Section atTime(double sec)const{return lookup(sec,[](auto& p){return p.time;});}
 Section atFrame(Frame f,double rate)const{return atTime((f+.499999)/rate);}
 double startOf(int bar)const{return lookup(bar,[](auto& p){return p.measure;}).startOf(bar);}
 double beatAt(Frame f,double rate)const{
  auto p=atFrame(f,rate);
  return f==std::llround(p.time*rate)?p.at:p.beatAt(f/rate);
 }
 double timeAt(double b)const{return atBeat(b).timeAt(b);}
 double audioBeats(double b,double seconds)const{
  auto end=timeAt(b)+seconds;return atTime(end).beatAt(end)-b;
 }
 double duration(const Region& c)const{return timeAt(c.end())-timeAt(c.at);}
 double bar()const{return num*4./den;}
 double spb(double rate)const{return rate*60./bpm;}
 Frame frame(double beat,double rate)const{return (Frame)std::llround(timeAt(beat)*rate);}
 int slice(Frame f,int n,double rate)const{
  if(sections.empty())return n;
  auto it=std::upper_bound(sections.begin(),sections.end(),f,[&](Frame v,const Section& p){return v<std::llround(p.time*rate);});
  return it==sections.end()?n:(int)std::min<Frame>(n,std::llround(it->time*rate)-f);
 }
 void compileMap(){
  require(sections.size()<=1024,"Tempo map exhausted");auto last=origin();
  for(auto& p:sections){
   require(p.measure>last.measure&&p.measure<100000&&finite(p.tempo,30,300)&&p.num>0&&p.num<=16&&(p.den==2||p.den==4||p.den==8||p.den==16),"Invalid tempo or meter change");
   p.at=last.startOf(p.measure);p.time=last.timeAt(p.at);last=p;
  }
 }
 void setSection(Section nextSection,bool remove=false){
  vector<double> lengths;for(auto& t:tracks)for(auto& c:t.clips)if(c.audio)lengths.push_back(duration(c));
  if(!nextSection.measure){
   require(!remove,"The starting tempo is required");bpm=nextSection.tempo;num=nextSection.num;den=nextSection.den;
   require(finite(bpm,30,300)&&num>0&&num<=16&&den>0,"Invalid initial tempo or meter");
  }else{
   std::erase_if(sections,[&](auto& p){return p.measure==nextSection.measure;});
   if(!remove)sections.push_back(nextSection);
   std::sort(sections.begin(),sections.end(),[](auto a,auto b){return a.measure<b.measure;});
  }
  compileMap();int i=0;
  for(auto& t:tracks)for(auto& c:t.clips)if(c.audio)c.len=audioBeats(c.at,lengths.at(i++));
 }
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
  if(b.audio){if(b.reverse)c->offset+=duration(b);else b.offset+=duration(*c);b.fadeIn=c->fadeOut=0;}
  c->notes.clear();auto old=b.notes;b.notes.clear();
  for(auto n:old){
   if(n.at<cut){auto left=n;left.len=std::min(left.len,cut-n.at);if(left.len>.00001)c->notes.push_back(left);}
   if(n.at+n.len>cut){if(n.at<cut){n.tie=n.id;n.len-=cut-n.at;}n.at=std::max(0.,n.at-cut);if(n.len>.00001)b.notes.push_back(n);}
  }
  ids(b);t.clips.push_back(b);
 }
 void tempo(double v){
  setSection({0,v,num,den});
 }
 Frame mediaFrames()const{
  Frame total=0;
  std::map<String,const Audio*> found;
  auto tally=[&](const shared_ptr<Audio>& a){
   if(!a)return;
   auto [it,first]=found.emplace(a->key,a.get());
   if(!first){require(it->second==a.get()||(!a->archiveHash.isEmpty()&&a->archiveHash==it->second->archiveHash),"Conflicting media identity");return;}
   require(a->b.getNumChannels()==2&&a->b.getNumSamples()>0&&a->b.getNumSamples()<=48000000&&finite(a->rate,8000,384000),"Invalid stereo media");
   total+=a->b.getNumSamples();require(total<=96000000,"Project media limit reached. Save the recording in a smaller song.");
  };
  for(auto& t:tracks){tally(t.sample);for(auto& a:t.pads)tally(a);for(auto& c:t.clips)tally(c.audio);}
  for(auto& p:saved)if(p)for(auto& t:p->tracks)for(auto& a:t.pads)tally(a);
  return total;
 }
 void validate()const;
};
inline bool guid(const String& s){return s.length()==32 && s.containsOnly("0123456789abcdefABCDEF");}
inline bool pluginKey(String s){return s.startsWith("v3-")&&guid(s.substring(3));}
inline void Song::validate()const{
 mediaFrames();generator.validate();
 require(pitchShift>=-6&&pitchShift<=6&&presetKind>=0&&presetKind<=4,"Invalid project settings");
 for(auto& p:saved){require(p&&p->saved.empty()&&p->presetKind&&p->tracks.size()<=1,"Invalid preset");p->validate();}
 for(auto& t:tracks){require(t.padSide>=4&&t.padSide<=6,"Invalid grid");if(t.sound==kit)for(auto& a:t.padState)a.validate();}
 require(guid(uid)&&name.isNotEmpty()&&name.length()<=150&&next>0&&next<1000000000,"Invalid project identity");
 require(finite(bpm,30,300)&&num>=1&&num<=16&&(den==2||den==4||den==8||den==16)&&key>=0&&key<12&&finite(loopA,0,100000)&&finite(loopB,loopA+.0625,100010),"Invalid tempo, cycle or meter");
 require(finite(master,-72,12)&&finite(ceiling,-18,0)&&finite(drive,0,24)&&tracks.size()<=maxTracks,"Invalid master");
 // A typical session has sequential IDs. Validate them with one bounded bit
 // table per edit. Sparse IDs in an imported or long-lived song stay legal.
 constexpr int denseLimit=1<<20;
 vector<uint64_t> used((std::min(next,denseLimit)+63)/64,0);
 require(plugins.size()<=1024,"Too many plug-in references");
 std::set<String> pluginIds;
 for(auto& p:plugins)require(pluginKey(p.id)&&p.name.isNotEmpty()&&p.name.length()<=256&&p.maker.length()<=256
   &&pluginIds.insert(p.id).second,"Invalid plug-in reference");
 std::set<int> sparse;
 size_t totalIds=0;
 auto checkId=[&](int x){
  require(x>0&&x<next,"Invalid ID");
  require(++totalIds<250000,"Session too large");
  if(x>=denseLimit){require(sparse.insert(x).second,"Duplicate ID");return;}
  auto mask=uint64_t(1)<<(x&63);
  auto& word=used[x>>6];
  require((word&mask)==0,"Duplicate ID");
  word|=mask;
 };
 auto checkFX=[&](auto& chain,int owner=0){require(chain.size()<=12,"Maximum 12 effects per strip");for(auto& fx:chain){
  checkId(fx.id);require((customFX(fx.name)||knownFX(fx.name)||pluginKey(fx.name))&&fx.state.length()<=8000000,"Invalid insert");
  require(fx.settings.empty()||((customFX(fx.name)||pluginKey(fx.name))&&fx.settings.size()<=8192),"Invalid parameter collection");
  for(auto& [key,value]:fx.settings)require(key.isNotEmpty()&&key.length()<256&&finite(value,0,1),"Invalid insert adjustment");
  if(customFX(fx.name)){
   auto shape=CurveFX::decode(fx.state);
   if(shape.key)require(fx.name==dynamicsID&&shape.key!=owner&&index(shape.key)>=0&&tracks[index(shape.key)].sound!=group,"Choose a different audio or instrument key");
  }
  if(knownFX(fx.name))require(fx.state.isEmpty()||(fx.state.startsWith("p:")&&fx.state.length()<8192&&fx.state.substring(2).containsOnly("0123456789.,-")),"Unsupported effect state");
 }};
 lanes.check();require(finite(masterPan,-1,1),"Invalid master pan");checkFX(inserts);
 for(auto& t:tracks){
  checkId(t.id);checkFX(t.inserts,t.id);t.lanes.check();
  if(t.sound==bankSound)require(t.soundFile.isNotEmpty()&&t.soundFile.length()<420&&!t.soundFile.contains("..")&&!t.soundFile.containsAnyOf(":\\")&&!t.soundFile.startsWith("/")&&t.program>=0&&t.program<65536,"Invalid instrument reference");
  require(t.name.isNotEmpty()&&t.name.length()<=128&&t.colour>=0&&t.colour<10&&t.sound>=keys&&t.sound<=singularity&&(t.sound!=singularity||t.signature)&&t.root>=0&&t.root<=127&&
   (t.sound!=external||pluginKey(t.instrument))&&t.voiceState.length()<=8000000,"Invalid track");
  require(t.oscA>=0&&t.oscA<=5&&t.oscB>=0&&t.oscB<=5&&t.interval>=-24&&t.interval<=24&&t.mode>=0&&t.mode<=2&&
   finite(t.noise,0,1)&&finite(t.resonance,0,1)&&finite(t.env,-1,1)&&finite(t.wobble,0,1)&&finite(t.width,.05,.95)&&finite(t.decay,0,4)&&finite(t.sustain,0,1)&&finite(t.drive,0,1)&&t.patchName.length()<129,"Invalid synth patch");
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
   if(c.audio)require(c.notes.empty()&&c.offset+duration(c)<c.audio->seconds()+.001,"Region exceeds source");
   for(auto n:c.notes){checkId(n.id);auto& a=n.expression;
    require(a.root>=0&&a.root<128&&a.role>=0&&a.role<=6&&a.count>0&&a.count<=16&&a.rank>=0&&a.rank<a.count&&a.order>=0&&a.order<a.count&&a.pass>=0&&a.pass<16,"Invalid note articulation");require(n.pitch>=0&&n.pitch<128&&finite(n.vel,0,1)&&finite(n.at,-100000,100000)&&finite(n.len,.000001,100000),"Invalid MIDI note");}
  }
 }
}
inline Song example(){
 Song s;s.master=-2;s.name="Violet Hours";s.bpm=104;s.minor=true;s.key=9;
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
