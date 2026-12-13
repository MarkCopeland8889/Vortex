#pragma once
#include "../src/Scanner.hpp"
namespace va {
inline int checkStock(File dir,int offset){
 dir.createDirectory();auto file=dir.getChildFile("stock.txt");if(!offset)file.replaceWithText("");
 Catalog all;stockCatalog(all);int index=0;
 require(!all.empty(),"Missing stock catalog");
 if(offset==0){
  Catalog rescanned;auto bundle=assets("Processors").getChildFile("Linux Studio Plugins/LSP.vst3");
  ScanQueue scan(rescanned,dir.getChildFile("BundleCheck"),{bundle});
  for(int i=0;i<9000&&!scan.finished;++i){scan.poll();if(!scan.finished)MessageManager::getInstance()->runDispatchLoopUntil(5);}
  require(scan.finished&&scan.failed==0&&scan.ok==198,"The selected LSP bundle did not scan");
  for(auto& [key,xml]:rescanned)require(all.count(key)&&parseDesc(xml).fileOrIdentifier==bundle.getFullPathName(),"Inconsistent scanned class");
  file.appendText("RESCAN 198 LSP classes with stable bundle paths\n");
 }
 ClockInfo clock;Buffer b(2,block);MidiBuffer events;
 for(auto& [id,xml]:all){
  if(index++<offset)continue;auto d=parseDesc(xml);file.appendText("LOAD "+String(index)+" "+d.name+"\n");
  try{
   auto p=create(id,"",48000,true,all);int exposed=0;
   for(int i=0;i<p->count();++i)if(p->writable(i))++exposed;
   for(int i=0;i<16;++i){
    b.clear();events.clear();clock.set(48000,i*block,i*block/24000.,120,4,4,true);
    if(d.isInstrument){if(!i)events.addEvent(MidiMessage::noteOn(1,60,.8f),0);}
    else if(!i)b.setSample(0,0,.25f);
    p->process(b,events,block,clock);
    require(std::isfinite(b.getMagnitude(0,block)),"Non-finite output");
   }
   file.appendText("PASS "+id+" "+String(exposed)+"/"+String(p->count())+" "+d.name+"\n");
  }catch(const std::exception& e){file.appendText("SKIP "+id+" "+d.name+" / "+e.what()+"\n");}
 }
 file.appendText("Complete "+String(index)+"\n");
 Song s;s.limit=false;s.name="Surge and LSP";auto& v=s.add(external,"Surge XT");String effect;
 for(auto& [key,xml]:all){
  auto name=parseDesc(xml).name;if(name=="Surge XT")v.instrument=key;if(name=="Compressor Stereo")effect=key;
 }
 require(v.instrument.isNotEmpty()&&effect.isNotEmpty(),"Missing bundled processors");
 auto& c=s.region(v,0,4,"Test");s.note(c,55,0,1.8);s.note(c,60,2,1.8);
 int insert=s.next++;v.inserts.push_back({effect,"",false,insert});
 for(auto& id:{v.instrument,effect}){
  auto proc=create(id,{},48000,false,all);
  auto editor=unique_ptr<AudioProcessorEditor>(proc->editor());require(!!editor,"Missing plug-in interface");
  file.appendText("EDITOR "+proc->title()+" "+editor->getBounds().toString()+"\n");editor.reset();
  if(id==effect){
   v.inserts[0].state=proc->state();
   int p=0;while(p<proc->count()&&!proc->label(p).containsIgnoreCase("threshold"))++p;
   require(p<proc->count()&&proc->writable(p),"Missing Compressor threshold");
   auto& lane=v.lanes.get("fx."+String(insert)+"."+proc->parameterKey(p),proc->label(p));lane.insert(0,.4f);lane.insert(2,.8f);
  }else v.voiceState=proc->state();
 }
 auto path=dir.getChildFile("Surge.vtxsong");SessionIO::write(path,s);
 auto r=make_unique<Renderer>(SessionIO::read(path),48000,all,true);
 auto& channel=*r->strips[0];
 require(channel.mod.writes.size()==1&&channel.mod.targets.size()>500,"Parameter discovery failed");
 int param=channel.mod.writes[0].param;
 r->render(0,block,true);float start=channel.fx.fx[0]->read(param);
 r->render(s.frame(2,48000),block,true);float end=channel.fx.fx[0]->read(param);
 file.appendText("AUTOMATION "+channel.fx.fx[0]->label(param)+" "+number(start,4)+" to "+number(end,4)+"\n");
 require(std::abs(start-.4f)<.01&&std::abs(end-.8f)<.01,"Compressor did not follow lane");
 r.reset();r=make_unique<Renderer>(s,48000,all,true);
 auto wav=dir.getChildFile("Surge.wav");bounce(*r,wav,4,.25);auto audio=readSound(wav);float peak=audio->b.getMagnitude(0,audio->b.getNumSamples());
 require(finite(peak,.00001,10),"Native instrument silent");file.appendText("RENDER Surge XT through LSP Compressor Stereo "+number(toDb(peak),2)+" dBFS\n");return 0;
}
inline int checkBanks(File dir){
 dir.createDirectory();auto file=dir.getChildFile("sounds.txt");file.replaceWithText("");
 try{
  auto choices=soundChoices();
  auto inventory=dir.getChildFile("Sound catalog.csv");
  String csv="Source,Family,Patch,Index\n";int sfz=0;
  for(auto& c:choices){
   auto field=[](String value){return "\""+value.replace("\"","\"\"")+"\"";};
   csv+=field(c.path)+","+field(c.family)+","+field(c.name)+","+String(c.program)+"\n";
   if(c.path.endsWithIgnoreCase(".sfz")){
    Track t;t.preset(bankSound);t.soundFile=c.path;t.patchName=c.name;
    LibraryVoice loaded(t,48000,true);++sfz;
   }
  }
  inventory.replaceWithText(csv);file.appendText(String(sfz)+" SFZ mappings parsed\n");
  Song score;score.bpm=105;score.name="Library session";score.master=-6;
  auto add=[&](String file,int preset,String name,int note,double start){
   auto& t=score.add(bankSound,name);t.soundFile=file;t.patchName=name;t.program=preset;
   auto& c=score.region(t,start,4,name);
   for(int j=0;j<4;++j)score.note(c,note+std::array<int,4>{0,3,7,5}[j],j,.84,.87f);
  };
  for(auto path:StringArray{"FluidR3 GM.sf2","GeneralUser GS.sf2"}){
   auto* bank=sourceBank(libraryFile(path));
   Track t;t.preset(bankSound);t.soundFile=path;int heard=0;
   for(int i=0;i<=128;++i){
    t.program=tsf_get_presetindex(bank,i==128?128:0,i==128?0:i);require(t.program>=0,"Missing GM program");
    if(i==0)add(path,t.program,path,60,score.tracks.size()*4.);
    LibraryVoice instrument(t,48000,true);
    // FluidR3 program 43 maps only up to A3 (57).
    int audition=i==43?48:60;
    for(int key=i==128?35:audition;key<=(i==128?81:audition);++key){
     Buffer b(2,block);MidiBuffer m;m.addEvent(MidiMessage::noteOn(1,key,.9f),0);
     float peak=0;
     for(int j=0;j<75;++j){instrument.process(b,m,block,{});m.clear();peak=std::max(peak,b.getMagnitude(0,block));}
     if(peak>1e-6)++heard;else file.appendText("SILENT "+path+" "+String(i)+" "+String(key)+"\n");
     tsf_reset(instrument.font.get());
    }
   }
   file.appendText(path+" "+String(tsf_get_presetcount(bank))+" presets, "+String(heard)+"/175 GM tones and percussion keys audible\n");
   require(heard==175,"Silent GM sounds");
  }
  int strings=0,brass=0,drums=0;
  for(auto& opt:choices){
   if(opt.family=="Strings"&&opt.name.startsWith("1st-violin-SEC")&&opt.name.endsWith("-staccato")&&!strings++){add(opt.path,0,opt.name,67,8);}
   if(opt.family=="Brass"&&opt.name.contains("trumpet")&&opt.name.endsWith("staccato")&&!brass++){add(opt.path,0,opt.name,60,12);}
   if(opt.path=="Salamander/ALL.sfz"){++drums;add(opt.path,0,opt.name,35,16);}
  }
  file.appendText(String(choices.size())+" sound choices\n");require(strings&&brass&&drums,"Missing instrument family");
  SessionIO::write(dir.getChildFile("Library.vtxsong"),score);
  auto live=make_unique<Renderer>(SessionIO::read(dir.getChildFile("Library.vtxsong")),48000,Catalog{},true);
  for(auto& t:live->song.tracks){
   float peak=0;
   for(int k=0;k<120;++k){live->render(score.frame(t.clips[0].at,48000)+k*block,block,true);peak=std::max(peak,live->strip(t.id)->peak.load());}
   file.appendText(t.soundFile+" peak "+number(peak,6)+"\n");require(finite(peak,.00001,4),"Silent or invalid instrument");
  }
  auto next=make_unique<Renderer>(score,48000,Catalog{},false);score.master=-7;
  auto edited=make_unique<Renderer>(score,48000,Catalog{},false,false,next.get());
  for(auto& t:score.tracks)require(next->strip(t.id)->instrument==edited->strip(t.id)->instrument&&live->strip(t.id)->instrument!=edited->strip(t.id)->instrument,"Sampler voice transfer error");
  file.appendText("PASS live sampler retention and isolated export voices\n");next.reset();edited.reset();
  auto path=dir.getChildFile("Library.wav");live.reset();live=make_unique<Renderer>(score,48000,Catalog{},true);
  bounce(*live,path,20,1);file.appendText("PASS library render\n");return 0;
 }catch(const std::exception& e){file.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
}
