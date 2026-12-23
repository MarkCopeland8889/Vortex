#pragma once
#include "../src/Studio.hpp"
namespace va {
// Optional Windows integration check. This uses only the registered Vital
// class at its conventional location and a synthetic song in the test folder.
inline int checkVital(File dir,File registry,bool reopened){
 dir.createDirectory();auto log=dir.getChildFile(reopened?"vital-reopen.txt":"vital.txt");
 log.replaceWithText("Vortex / Vital   "+String(reopened?"new process":"initial process")+"\n");
 try{
  auto check=[&](bool ok,String label){require(ok,label);log.appendText("PASS "+label+"\n");};
  auto app=make_unique<Studio>(true,registry);auto& ui=*app;auto& engine=ui.engine;
  String vital;
  auto expected=File("C:/Program Files/Common Files/VST3/Vital.vst3");
  for(auto& [key,xml]:ui.catalog){
   auto d=parseDesc(xml);
   if(d.isInstrument&&d.name=="Vital"&&File(d.fileOrIdentifier)==expected)vital=key;
  }
  check(vital.isNotEmpty()&&installed(ui.catalog,vital),"Registered Vital module   "+vital);
  auto render=[&](int n=24000){
   Buffer audio(2,n);engine.process(nullptr,0,audio.getArrayOfWritePointers(),2,n);engine.collect();
   if(engine.running)ui.starting=false;
   return audio.getMagnitude(0,n);
  };
  auto audible=[&](String label){auto peak=render();check(peak>.0001f&&peak<10.f,label+"   peak "+String(peak,6));};
  auto file=dir.getChildFile("sustained.vtxsong");
  if(!reopened){
   Song s;auto& t=s.add(external,"External test");t.instrument=vital;s.limit=false;
   auto& c=s.region(t,0,8,"long");s.note(c,60,0,5);
   ui.activate(s);render(512);
   auto instance=engine.newest->processorAt(t.id,0);require(instance!=nullptr,"Vital instance");
   ui.song.tracks.front().voiceState=instance->state();
   describePlugins(ui.song,ui.catalog);ui.doc.save(file);
   check(SessionIO::read(file).tracks[0].voiceState.isNotEmpty(),"Saved Vital state");
   auto folder=dir.getChildFile("registrations");
   require(folder.createDirectory().wasOk(),"Create registry");
   saveRegistration(folder,vital,ui.catalog.at(vital));
   auto bad=folder.getChildFile("v3-"+Uuid().toString()+".xml");
   require(bad.replaceWithText(ui.catalog.at(vital)),"Prepare mismatched plugin key");
   Catalog verified;check(readRegistrations(verified,folder)==1&&verified.contains(vital),"Registration round trip rejects mismatched keys");
  }else{
   ui.openFile(file);render(512);
   check(!ui.missingPlugins()&&!ui.safeMode&&ui.song.plugins.size()==1&&ui.song.plugins.front().name=="Vital"&&
     ui.song.tracks[0].instrument==vital&&ui.song.tracks[0].voiceState.isNotEmpty()&&engine.live->processorAt(ui.selected,0)!=nullptr,
     "New process reopened saved Vital patch and class");
  }
  engine.loop=false;
  for(int i=0;i<2;++i){
   engine.go(0);ui.playStop();audible("From start");
   ui.setMonitor(1);ui.setBuffer(32);audible("Switch mid-note");
   ui.setMonitor(0);audible("Restore mix mid-note");
   ui.playStop();render(2048);ui.playStop();audible("Resume mid-note");
   engine.go(1);audible("Seek into sustained note");
   ui.enablePlugins(true);audible("Reload full mix during playback");
   ui.playStop();render(4096);
   ui.press(66);audible("Live key");ui.release(66);render();
  }
  ui.setTranspose(4);ui.voicing=1;ui.syncPlay();render(128);
  ui.press(60);audible("First chord with +4");ui.press(67);audible("Shared G retrigger");
  check(engine.live->strip(ui.selected)->voicesByKey[71]==2,"Two overlapping B4 owners in the VST3 host");
  ui.release(60);audible("Remaining chord");check(engine.live->strip(ui.selected)->voicesByKey[71]==1,"One shared owner after first release");
  ui.release(67);render(2048);check(!engine.live->strip(ui.selected)->voicesByKey[71],"Both releases reached the host");
  log.appendText("Vital checks passed.\n");return 0;
 }catch(const std::exception& e){log.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
}
