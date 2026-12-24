#pragma once
#include "Song.hpp"
namespace va {
struct SessionIO {
 File folder;
 bool loading=false;
 std::map<String,shared_ptr<Audio>> cache;
 Frame frames=0;
 template<class T>void attr(XmlElement& node,const char* key,T& v){
  if(!loading){node.setAttribute(key,var(v).toString());return;}
  require(node.hasAttribute(key),"Missing project field "+String(key));
  String z=node.getStringAttribute(key);
  if constexpr(std::is_same_v<T,String>)v=z;
  else if constexpr(std::is_integral_v<T>){
   require(z==String(z.getIntValue())&&(!std::is_same_v<T,bool>||z=="1"||z=="0"),"Invalid integer");v=(T)z.getIntValue();
  }else{
   auto raw=z.toStdString();char* tail=nullptr;
   double n=std::strtod(raw.c_str(),&tail);require(!raw.empty()&&tail==raw.c_str()+raw.size()&&std::isfinite(n),"Invalid number");v=(T)n;
  }
 }
 template<typename T,typename F>void seq(XmlElement& x,const char* tag,vector<T>& items,F each){
  if(loading){
   for(auto* z:x.getChildIterator())if(z->hasTagName(tag)){items.emplace_back();each(*z,items.back());}
  }else for(auto& item:items)each(*x.createNewChildElement(tag),item);
 }
 void audio(XmlElement& x,shared_ptr<Audio>& a){
  String k=a?a->key:String{};attr(x,"audio",k);if(k.isEmpty())return;
  require(guid(k),"Invalid media identity");
  auto dir=folder.getChildFile("Audio");require(!dir.isSymbolicLink(),"Cannot use linked media folders");auto file=dir.getChildFile(k+".wav");
  require(!file.isSymbolicLink(),"Cannot use linked media");
  auto signature=[&]{return std::pair<Time,int64_t>(file.getLastModificationTime(),file.getSize());};
  auto location=file.getFullPathName();
  if(loading){
   auto expected=x.getStringAttribute("sha256");
   if(!cache.count(k)){
    require(file.existsAsFile()&&file.getSize()>0&&file.getSize()<=400000000,"Missing or invalid media "+k+".wav");
    auto digest=SHA256(file).toHexString();
    require(expected.isEmpty()||expected==digest,"Recording changed on disk. Restore "+k+".wav from a backup.");
    auto decoded=readSound(file);decoded->key=k;decoded->archiveHash=digest;decoded->verified[location]=signature();
    frames+=decoded->b.getNumSamples();require(frames<=96000000,"Media limit exceeded");cache[k]=decoded;
   }
   a=cache.at(k);require(expected.isEmpty()||expected==a->archiveHash,"Inconsistent media checksum");
  }else{
   bool fresh=!file.existsAsFile();
   if(fresh){require(dir.createDirectory().wasOk(),"Cannot create media folder");saveAudio(*a,file);}
   auto known=a->verified.find(location);
   if(fresh||known==a->verified.end()||known->second!=signature()){
    require(file.getSize()>0&&file.getSize()<=400000000,"Bad media size");
    auto digest=SHA256(file).toHexString();
    require((fresh&&a->archiveHash.isEmpty())||a->archiveHash==digest,"Recording changed. Save a copy to a new folder.");
    a->archiveHash=digest;a->verified[location]=signature();
   }
   x.setAttribute("sha256",a->archiveHash);
  }
 }
 void chain(XmlElement& root,vector<Fx>& z){
  seq(root,"insert",z,[&](XmlElement& f,Fx& a){attr(f,"id",a.id);attr(f,"name",a.name);attr(f,"bypass",a.bypass);attr(f,"state",a.state);
   if(loading){
    for(auto* n:f.getChildIterator())if(n->hasTagName("adjust")){
     String key;float value=0;attr(*n,"parameter",key);attr(*n,"value",value);
     require(a.settings.size()<8192&&a.settings.emplace(key,value).second,"Duplicate or excessive insert parameters");
    }
   }else for(auto& [key,value]:a.settings){
    auto* n=f.createNewChildElement("adjust");n->setAttribute("parameter",key);attr(*n,"value",value);
   }
  });
 }
 void envelopes(XmlElement& owner,Automation& lanes){
  seq(owner,"lane",lanes.lanes,[&](XmlElement& v,Envelope& a){
   attr(v,"target",a.target);attr(v,"title",a.name);attr(v,"read",a.enabled);attr(v,"shape",a.shape);
   seq(v,"node",a.points,[&](XmlElement& item,Point& p){attr(item,"time",p.at);attr(item,"value",p.db);if(!loading||item.hasAttribute("bend"))attr(item,"bend",p.bend);});
  });
 }
 void program(XmlElement& root,Generator& g){
#define PROP(x) attr(root,#x,g.x)
  if(!loading||root.hasAttribute("arpSpeed")){PROP(arpSpeed);PROP(strumSpeed);}
  PROP(voicing);PROP(inversion);PROP(grid);PROP(arp);PROP(strum);PROP(mode);PROP(direction);PROP(range);PROP(focus);PROP(extraA);PROP(extraS);
  PROP(rotate);PROP(build);PROP(advanced);PROP(reverse);PROP(quant);PROP(swing);PROP(strumSwing);PROP(gate);PROP(gridRecord);
#undef PROP
  auto order=[&](XmlElement& x,Order& o){seq(x,"n",o,[&](XmlElement& y,int& n){attr(y,"id",n);});};
  auto passes=[&](XmlElement& x,Passes& p){seq(x,"pass",p,order);};
  if(loading){g.lines.clear();g.strokes.clear();}
  seq(root,"line",g.lines,passes);passes(root,g.strokes);
  auto variation=[&](XmlElement& x,Variation& v){attr(x,"shape",v.shape);attr(x,"spread",v.spread);attr(x,"style",v.style);attr(x,"custom",v.custom);order(x,v.notes);};
  if(loading){
   for(auto* x:root.getChildIterator())if(x->hasTagName("trigger"))seq(*x,"chord",g.keys[x->getIntAttribute("key",-1)],variation);
  }else for(auto& [id,v]:g.keys){
   auto* x=root.createNewChildElement("trigger");x->setAttribute("key",id);seq(*x,"chord",v,variation);
  }
 }
 void pad(XmlElement& x,PadSettings& p){
#define PROP(v) attr(x,#v,p.v)
  PROP(lo);PROP(hi);PROP(volume);PROP(pan);PROP(pitch);PROP(fine);PROP(attack);PROP(release);PROP(reverse);PROP(mute);PROP(mode);PROP(envelope);
#undef PROP
  for(int i=0;i<4;++i)seq(x,("curve"+String(i)).toRawUTF8(),p.curves[i].points,[&](XmlElement& y,Point& q){attr(y,"at",q.at);attr(y,"value",q.db);attr(y,"bend",q.bend);});
 }
 void visit(XmlElement& root,Song& s,bool nested=false){
#define FIELD(node,obj,key) attr(node,#key,obj.key)
  if(!loading||root.hasAttribute("pitchShift")){
   FIELD(root,s,pitchShift);FIELD(root,s,presetKind);program(root,s.generator);
   if(!nested)seq(root,"preset",s.saved,[&](XmlElement& x,shared_ptr<Song>& p){if(loading)p=make_shared<Song>();visit(x,*p,true);});
  }
  FIELD(root,s,uid);FIELD(root,s,name);FIELD(root,s,next);FIELD(root,s,bpm);FIELD(root,s,num);FIELD(root,s,den);FIELD(root,s,key);FIELD(root,s,minor);
  if(!loading||root.hasAttribute("fixedCycle"))FIELD(root,s,fixedCycle);
  FIELD(root,s,loopA);FIELD(root,s,loopB);FIELD(root,s,limit);FIELD(root,s,master);FIELD(root,s,drive);FIELD(root,s,ceiling);
  seq(root,"section",s.sections,[&](XmlElement& p,Section& v){FIELD(p,v,measure);FIELD(p,v,tempo);FIELD(p,v,num);FIELD(p,v,den);});
  if(loading)s.compileMap();
  seq(root,"processor",s.plugins,[&](XmlElement& z,PluginIdentity& p){
   FIELD(z,p,id);FIELD(z,p,name);FIELD(z,p,maker);FIELD(z,p,uid);FIELD(z,p,instrument);
  });
  if(!loading||root.hasAttribute("masterPan"))FIELD(root,s,masterPan);envelopes(root,s.lanes);
  chain(root,s.inserts);
  seq(root,"strip",s.tracks,[&](XmlElement& z,Track& t){
   FIELD(z,t,id);FIELD(z,t,name);FIELD(z,t,sound);FIELD(z,t,colour);FIELD(z,t,parent);FIELD(z,t,db);FIELD(z,t,pan);
   FIELD(z,t,mute);FIELD(z,t,solo);FIELD(z,t,ghost);FIELD(z,t,side);FIELD(z,t,keyGain);FIELD(z,t,relMs);
   if(!loading||z.hasAttribute("sendBus")){
    FIELD(z,t,sendBus);FIELD(z,t,sendDb);FIELD(z,t,sendPan);FIELD(z,t,preSend);
    FIELD(z,t,postKey);FIELD(z,t,trim);FIELD(z,t,polarity);
   }
   if(!loading||z.hasAttribute("oscA")){
    FIELD(z,t,oscA);FIELD(z,t,oscB);FIELD(z,t,interval);FIELD(z,t,mode);FIELD(z,t,patchName);
    FIELD(z,t,noise);FIELD(z,t,resonance);FIELD(z,t,env);FIELD(z,t,wobble);FIELD(z,t,width);
    FIELD(z,t,decay);FIELD(z,t,sustain);FIELD(z,t,drive);
   }
   FIELD(z,t,tone);FIELD(z,t,attack);FIELD(z,t,release);FIELD(z,t,detune);FIELD(z,t,blend);FIELD(z,t,sub);
   if(t.sound==singularity){
    auto state=std::make_unique<sg::Session>();
    if(loading){
     MemoryOutputStream bytes;auto data=z.getStringAttribute("singularity");
     require(data.length()<22000000&&Base64::convertFromBase64(bytes,data),"Bad Singularity state");
     MemoryInputStream input(bytes.getData(),bytes.getDataSize(),false);sg::Fields{nullptr,&input}.visit(*state);
     t.setSignature(state->sound);
    }else{
     state->sound=*t.signature;MemoryOutputStream bytes;sg::Fields{&bytes,nullptr}.visit(*state);
     z.setAttribute("singularity",Base64::toBase64(bytes.getData(),bytes.getDataSize()));
    }
   }
   if(t.sound==bankSound){FIELD(z,t,soundFile);FIELD(z,t,program);}envelopes(z,t.lanes);
   if(!loading||z.hasAttribute("padSide")){FIELD(z,t,padSide);FIELD(z,t,factory);FIELD(z,t,unpitched);}
   FIELD(z,t,root);FIELD(z,t,instrument);FIELD(z,t,voiceState);audio(z,t.sample);chain(z,t.inserts);
   if(loading){
    for(auto* slot:z.getChildIterator())if(slot->hasTagName("pad")){
     int i=slot->getIntAttribute("index",-1);require(i>=0&&i<36&&!t.pads[i],"Invalid drum pad");
     attr(*slot,"label",t.padNames[i]);audio(*slot,t.pads[i]);if(!loading||slot->hasAttribute("lo"))pad(*slot,t.padState[i]);
    }
   }else for(int i=0;i<36;++i)if(t.pads[i]||t.sound==kit){
    auto* slot=z.createNewChildElement("pad");slot->setAttribute("index",i);attr(*slot,"label",t.padNames[i]);audio(*slot,t.pads[i]);if(!loading||slot->hasAttribute("lo"))pad(*slot,t.padState[i]);
   }
   seq(z,"point",t.curve,[&](XmlElement& p,Point& v){FIELD(p,v,at);FIELD(p,v,db);});
   seq(z,"region",t.clips,[&](XmlElement& y,Region& c){
    FIELD(y,c,id);FIELD(y,c,name);FIELD(y,c,at);FIELD(y,c,len);FIELD(y,c,offset);FIELD(y,c,reverse);
    FIELD(y,c,gain);FIELD(y,c,fadeIn);FIELD(y,c,fadeOut);audio(y,c.audio);
    seq(y,"note",c.notes,[&](XmlElement& w,Note& n){FIELD(w,n,id);FIELD(w,n,pitch);FIELD(w,n,at);FIELD(w,n,len);FIELD(w,n,vel);if(!loading||w.hasAttribute("tie")){FIELD(w,n,tie);}
     auto& a=n.expression;
     if(loading?w.hasAttribute("role"):a.count!=1||a.role||a.pass){
      FIELD(w,a,role);FIELD(w,a,root);FIELD(w,a,count);FIELD(w,a,rank);FIELD(w,a,order);FIELD(w,a,pass);
     }
    });
   });
  });
#undef FIELD
 }
 static void write(File path,Song& song,int revision=1){
  song.validate();auto folder=path.getParentDirectory();require(folder.createDirectory().wasOk(),"Cannot create song folder");
  SessionIO io{folder};XmlElement xml("vortex-session");xml.setAttribute("version",4);xml.setAttribute("revision",revision);io.visit(xml,song);
  TemporaryFile work(path);
  require(xml.writeTo(work.getFile())&&work.getFile().getSize()<64000000,"Project write failed. Check free space and permissions.");
  auto check=parseXML(work.getFile());
  require(check&&check->isEquivalentTo(&xml,true),"Incomplete project write. Original preserved.");
  require(work.overwriteTargetFileWithTemporary(),"Cannot commit project. Check permissions.");
 }
 static bool currentVersion(File path){
  if(path.isSymbolicLink()||path.getSize()<=0||path.getSize()>=64000000)return false;
  auto text=path.loadFileAsString();
  if(text.containsIgnoreCase("<!DOCTYPE")||text.containsIgnoreCase("<!ENTITY"))return false;
  auto xml=parseXML(text);
  return xml&&xml->hasTagName("vortex-session")&&xml->getIntAttribute("version")==4;
 }
 static Song read(File path,bool* earlier=nullptr){
  require(path.getSize()>0&&path.getSize()<64000000,"Missing or oversized project");
  auto txt=path.loadFileAsString();require(!txt.containsIgnoreCase("<!DOCTYPE")&&!txt.containsIgnoreCase("<!ENTITY"),"Invalid project contents");
  require(txt.contains("<vortex-session")&&!txt.containsChar(0x1a),"Incomplete project");
  auto xml=parseXML(txt);require(xml&&xml->hasTagName("vortex-session")&&(xml->getIntAttribute("version")==4||xml->getIntAttribute("version")==3||(path.hasFileExtension("vtxsound")&&xml->getIntAttribute("version")==2)),"Expected a Vortex 0.4 or 0.5 project.");
  if(earlier)*earlier=xml->getIntAttribute("version")==3;
  auto dir=path.getParentDirectory();
  if(path.hasFileExtension("vtxbackup")&&dir.getFileName()=="Backups")dir=dir.getParentDirectory();
  SessionIO io{dir,true};Song s;io.visit(*xml,s);s.validate();return s;
 }
};
struct Document {
 Song song;
 struct Change{Song before;String label;std::set<int> timeline;};
 std::deque<Change> past,future;
 int revision=1; bool dirty=false;
 File file;
 template<typename F>void edit(String label,F change,int expected=-1){
  require(expected<0||revision==expected,"The song changed. Try the edit again.");
  Song result=song;change(result);result.validate();
  past.push_back({std::move(song),label});if(past.size()>64)past.pop_front();
  future.clear();song=std::move(result);++revision;dirty=true;
 }
 String history(bool redo){
  auto& from=redo?future:past;auto& to=redo?past:future;
  require(!from.empty(),redo?"Nothing to redo":"Nothing to undo");
  auto label=from.back().label;to.push_back({std::move(song),label,std::move(from.back().timeline)});song=std::move(from.back().before);from.pop_back();++revision;dirty=true;
  return (redo?"Redid ":"Undid ")+label;
 }
 File recovery()const{return dataRoot().getChildFile("Recovery").getChildFile(song.uid).getChildFile("Autosave.vtxsong");}
 void save(File dest){
  require(dest.hasFileExtension("vtxsong"),"Choose a .vtxsong file");
  SessionIO::write(dest,song,revision);dirty=false;file=dest;
 }
 void load(Song result,File dest={}){
  result.validate();song=std::move(result);file=dest;++revision;past.clear();future.clear();dirty=false;
 }
};
// Render and MIDI export must join the same contiguous split notes.
struct PerformedNote {Frame start,until;Note note;};
template<class Convert>inline vector<PerformedNote> performance(const Track& track,Convert position){
 vector<PerformedNote> starts;
 for(auto& clip:track.clips)for(auto n:clip.notes){
  if(!clip.audiblePart(n))continue;
  auto at=position(clip.at+n.at),stop=std::min(position(clip.end()),std::max(at+1,position(clip.at+n.at+n.len)));
  if(stop>at)starts.push_back({at,stop,n});
 }
 std::stable_sort(starts.begin(),starts.end(),[](auto& a,auto& b){return a.start<b.start;});
 std::unordered_map<Id,size_t> links;
 vector<PerformedNote> out;out.reserve(starts.size());
 for(auto& onset:starts){
  auto n=onset.note;auto link=links.find(n.tie);
  if(n.tie&&link!=links.end()){
   auto i=link->second;
   if(out[i].note.pitch==n.pitch&&out[i].until==onset.start){
    out[i].until=onset.until;links[n.id]=i;continue;
   }
  }
  links[n.id]=out.size();out.push_back(onset);
 }
 return out;
}
inline void writeMidi(Song s,File dest){
 MidiFile file;file.setTicksPerQuarterNote(960);
 MidiMessageSequence meta;
 meta.addEvent(MidiMessage::tempoMetaEvent((int)std::round(60000000./s.bpm)));meta.addEvent(MidiMessage::timeSignatureMetaEvent(s.num,s.den));
 for(auto& change:s.sections){
  meta.addEvent(MidiMessage::tempoMetaEvent((int)std::round(60000000./change.tempo)),change.at*960.);
  meta.addEvent(MidiMessage::timeSignatureMetaEvent(change.num,change.den),change.at*960.);
 }
 file.addTrack(meta);
 int channel=1;
 for(auto& t:s.tracks)if(t.midi()){
  MidiMessageSequence seq;seq.addEvent(MidiMessage::textMetaEvent(3,t.name));
  int ch=(t.sound>=kick&&t.sound<=hats)||t.sound==kit||(t.sound==bankSound&&t.soundFile.startsWith("Salamander/"))?10:channel;
  for(auto& p:performance(t,[](double beat)->Frame{return std::llround(beat*960.0);})){
   int pitch=s.pitchFor(t,p.note.pitch);if(pitch<0||pitch>127||(t.sound==kit&&!t.padActive(pitch-36)))continue;
   seq.addEvent(MidiMessage::noteOn(ch,pitch,p.note.vel),double(p.start));
   seq.addEvent(MidiMessage::noteOff(ch,pitch),double(p.until));
  }
  file.addTrack(seq);if(++channel==10)++channel;if(channel>16)channel=1;
 }
 TemporaryFile temp(dest);
 {auto stream=temp.getFile().createOutputStream();require(stream&&file.writeTo(*stream),"MIDI write failed");}
 require(temp.overwriteTargetFileWithTemporary(),"Cannot commit MIDI");
}
inline void importMidi(Song& s,File file,double at){
 auto input=file.createInputStream();MidiFile midi;require(file.getSize()<16000000&&input&&midi.readFrom(*input,true)&&midi.getTimeFormat()>0,"Expected a beat-based MIDI file");
 int count=0;
 for(int i=0;i<midi.getNumTracks();++i){
  auto* seq=midi.getTrack(i);Track* t=nullptr;Region* clip=nullptr;String name=file.getFileNameWithoutExtension();
  for(auto* ev:*seq){
   auto& m=ev->message;
   if(m.isTrackNameEvent())name=m.getTextFromTextMetaEvent().substring(0,80);
   if(!m.isNoteOn()||!ev->noteOffObject)continue;
   if(!t){t=&s.add(m.getChannel()==10?kit:keys,name);clip=&s.region(*t,at,s.bar(),t->name);}
   double st=m.getTimeStamp()/midi.getTimeFormat(),end=ev->noteOffObject->message.getTimeStamp()/midi.getTimeFormat();
   if(end>st){clip->len=std::max(clip->len,std::ceil(end/s.bar())*s.bar());s.note(*clip,m.getNoteNumber(),st,end-st,m.getFloatVelocity());++count;}
  }
 }
 require(count,"No notes found in MIDI file");
}
}
