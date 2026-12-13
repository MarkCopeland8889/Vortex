#pragma once
#include "../src/Scanner.hpp"
namespace va {
inline int nativeSession(File dir,File instrumentFile,File effect){
 dir.createDirectory();auto log=dir.getChildFile("native-session.txt");log.replaceWithText("Vortex offline integration\n");
 try{
  Catalog catalog;auto scannerDir=dir.getChildFile("Catalog");
  ScanQueue scan(catalog,scannerDir,{instrumentFile,effect,instrumentFile});
  for(int i=0;i<9000&&!scan.finished;++i){scan.poll();if(!scan.finished)MessageManager::getInstance()->runDispatchLoopUntil(5);}
  require(scan.finished&&scan.failed==0&&scan.index==2&&scan.ok>=2,"Could not scan an instrument and effect");
  log.appendText("PASS child scans with deduplication\n");
  ScanQueue bad(catalog,scannerDir,{dir.getChildFile("missing.vst3")});bad.poll();bad.poll();
  require(bad.failed==1&&bad.finished,"Expected missing-file failure");log.appendText("PASS failed file quarantine\n");
  ScanQueue cancelled(catalog,scannerDir,{effect});cancelled.poll();cancelled.stop();require(cancelled.stopped,"Cancel failed");log.appendText("PASS cancel\n");
  String synth,fx;
  for(auto& [key,xml]:catalog){
   auto d=parseDesc(xml);if(d.isInstrument)synth=key;else fx=key;
   log.appendText(d.name+"  "+d.version+"  "+(d.isInstrument?"instrument":"effect")+"\n");
  }
  require(synth.isNotEmpty()&&fx.isNotEmpty(),"Select one VST3 instrument and one effect");
  Song song;auto& t=song.add(external,"VST performance");t.instrument=synth;t.db=-14;
  auto& c=song.region(t,0,4,"Performance");for(int i=0;i<4;++i)song.note(c,60+i*2,i,.62,.53f);
  t.inserts.push_back({fx,"",false,song.next++});int count=0;
  for(auto& id:{synth,fx}){
   auto p=create(id,"",48000,false,catalog);
   if(auto* editor=p->editor()){
    ++count;auto bounds=editor->getBounds();delete editor;
    log.appendText("PASS native editor lifecycle  "+p->title()+"   "+bounds.toString()+"\n");
   }
   if(id==synth)t.voiceState=p->state();else t.inserts[0].state=p->state();
   require(p->state().isNotEmpty(),"Empty native state");
  }
  require(count==2,"Native editor unavailable");
  SessionIO::write(dir.getChildFile("native.vtxsong"),song);
  auto loaded=SessionIO::read(dir.getChildFile("native.vtxsong"));
  require(loaded.tracks[0].voiceState==t.voiceState&&loaded.tracks[0].inserts[0].state==t.inserts[0].state,"VST3 state changed on disk");
  log.appendText("PASS instrument and effect state after save / reopen\n");
  auto r=make_unique<Renderer>(loaded,48000,catalog,true);
  auto path=dir.getChildFile("native.wav");bounce(*r,path,4,.5);
  auto a=readSound(path);auto pk=a->b.getMagnitude(0,a->b.getNumSamples());
  require(finite(pk,.001,1.),"Native bounce silent or clipped");
  log.appendText("PASS rendered VST3 instrument through VST3 effect   peak "+number(toDb(pk),3)+" dBFS\n");
  return 0;
 }catch(const std::exception& e){log.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
}
