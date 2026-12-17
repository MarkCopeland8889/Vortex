#pragma once
#include "Song.hpp"
#define TSF_IMPLEMENTATION
#include "../third_party/music/tsf.h"
#include "../third_party/music/sfizz.h"
namespace va {
inline File assets(String folder){
 auto d=executable().getParentDirectory();
 return d.getChildFile(folder).isDirectory()?d.getChildFile(folder):d.getSiblingFile(folder);
}
inline File libraryFile(String id){
 auto root=assets("Sounds");
 require(!root.isSymbolicLink()&&!id.contains("..")&&!id.containsAnyOf(":\\")&&!id.startsWith("/"),"Invalid sound path");
 for(auto part:StringArray::fromTokens(id,"/","")){
  root=root.getChildFile(part);
  require(!root.isSymbolicLink(),"Linked samples are unavailable");
 }
 require(root.isAChildOf(assets("Sounds"))&&root.existsAsFile()&&root.hasFileExtension("sf2;sfz"),"Missing sound in Sounds: "+id);
 return root;
}
// The preview worker owns a separate cache. TinySoundFont copies and their
// reference counts stay on the owning thread, away from the audio callback.
inline tsf* sourceBank(const File& file){
 static thread_local std::map<String,shared_ptr<tsf>> banks;
 auto path=file.getFullPathName();
 auto& owner=banks[path];
 if(!owner){
  owner.reset(tsf_load_filename(path.toRawUTF8()),tsf_close);
  require(bool(owner),"Cannot read "+file.getFileName());
 }
 return owner.get();
}
struct SoundChoice{String path,family,name;int program=0;};
inline vector<SoundChoice> soundChoices(){
 vector<SoundChoice> result;
 const StringArray groups{"Pianos","Chromatic percussion","Organs","Guitars","Bass","Strings","Ensembles","Brass","Reeds","Pipes","Synth leads","Synth pads","Synth FX","World","Percussion","Sound effects"};
 auto root=assets("Sounds");
 for(auto file:root.findChildFiles(File::findFiles,false,"*.sf2")){
  if(file.isSymbolicLink())continue;
  auto* first=sourceBank(file);
  std::set<int> main;
  auto add=[&](int k,String group){if(k>=0){
   main.insert(k);
   result.push_back({file.getFileName(),group,String::fromUTF8(tsf_get_presetname(first,k)),k});
  }};
  for(int i=0;i<128;++i)add(tsf_get_presetindex(first,0,i),groups[i/8]);
  for(int i=0;i<128;++i)add(tsf_get_presetindex(first,128,i),"Drum kits");
  for(int i=0;i<tsf_get_presetcount(first);++i)if(!main.count(i))add(i,"Variations");
 }
 for(auto folder:StringArray{"Salamander","Strings","Brass","Woodwinds","Percussion","Vocals","Keys"}){
  String prefix=(folder=="Salamander"?"":"Virtual-Playing-Orchestra3/")+folder;
  auto parent=root.getChildFile(prefix);
  if(parent.isSymbolicLink()||parent.getParentDirectory().isSymbolicLink())continue;
  auto files=parent.findChildFiles(File::findFiles,false,"*.sfz");
  files.sort();
  for(auto file:files)if(!file.isSymbolicLink()){
   auto name=file.getFileNameWithoutExtension();
   result.push_back({prefix+"/"+file.getFileName(),folder,name=="ALL"?String("Full kit"):name});
  }
 }
 return result;
}
struct LibraryVoice final:Processor {
 unique_ptr<tsf,decltype(&tsf_close)> font{nullptr,tsf_close};
 unique_ptr<sfizz_synth_t,decltype(&sfizz_free)> player{nullptr,sfizz_free};
 int preset;
 String name;
 float temp[2*block]{};
 LibraryVoice(const Track& track,double rate,bool offline,File auditionFile={}):preset(track.program),name(track.patchName){
  auto path=auditionFile==File()?libraryFile(track.soundFile):auditionFile;
  if(path.hasFileExtension("sf2")){
   font.reset(auditionFile==File()?tsf_copy(sourceBank(path)):tsf_load_filename(path.getFullPathName().toRawUTF8()));
   require(font&&preset<tsf_get_presetcount(font.get()),"Missing SoundFont program");
   tsf_set_output(font.get(),TSF_STEREO_UNWEAVED,int(rate),-4);
   require(tsf_set_max_voices(font.get(),128)!=0,"Insufficient SoundFont memory");
  }else{
   player.reset(sfizz_create_synth());auto* p=player.get();
   require(p!=nullptr,"Insufficient memory for sfizz");
   sfizz_set_sample_rate(p,float(rate));sfizz_set_samples_per_block(p,block);
   sfizz_set_num_voices(p,64);if(offline)sfizz_enable_freewheeling(p);
   require(sfizz_load_file(p,path.getFullPathName().toRawUTF8())&&sfizz_get_num_regions(p)>0,"Cannot load "+name);
   sfizz_send_cc(p,0,1,95);sfizz_send_cc(p,0,11,114);sfizz_send_cc(p,0,7,110);
  }
 }
 String title()const override{return name;}
 int count()const override{return 0;}
 String label(int)const override{return {};}
 float read(int)const override{return 0;}
 void write(int,float)override{}
 String state()const override{return {};}
 int latency()const override{return 0;}
 void process(Buffer& b,MidiBuffer& midi,int n,const ClockInfo&)override{
  int pos=0;
  auto render=[&](int to){
   if(to<=pos)return;
   tsf_render_float(font.get(),temp,to-pos,0);
   b.copyFrom(0,pos,temp,to-pos);b.copyFrom(1,pos,temp+to-pos,to-pos);pos=to;
  };
  for(auto m:midi){
   if(m.numBytes!=3)continue;
   int when=std::clamp(m.samplePosition,0,n-1);
   auto msg=m.getMessage();
   if(auto* p=player.get()){
    if(msg.isNoteOn())sfizz_send_note_on(p,when,msg.getNoteNumber(),msg.getVelocity());
    else if(msg.isNoteOff())sfizz_send_note_off(p,when,msg.getNoteNumber(),0);
    else if(msg.isAllNotesOff()||msg.isAllSoundOff())sfizz_all_sound_off(p);
   }else{
    render(when);
    if(msg.isNoteOn())tsf_note_on(font.get(),preset,msg.getNoteNumber(),msg.getFloatVelocity());
    else if(msg.isNoteOff())tsf_note_off(font.get(),preset,msg.getNoteNumber());
    else if(msg.isAllNotesOff()||msg.isAllSoundOff())tsf_reset(font.get());
   }
  }
  if(player){float* out[]{b.getWritePointer(0),b.getWritePointer(1)};sfizz_render_block(player.get(),out,2,n);}else render(n);
 }
};
}
