#pragma once
#include "../src/Studio.hpp"
namespace va {
inline int checkLiveEditor(File dir){
 dir.createDirectory();auto log=dir.getChildFile("live-editor.txt");log.replaceWithText("Vortex / Native editor and input routing, offscreen\n");
 int checks=0;
 try{
  auto app=make_unique<Studio>(true);auto& ui=*app;
  auto check=[&](bool pass,String name){require(pass,name+" / "+ui.message);++checks;log.appendText("PASS "+name+"\n");};
  auto render=[&](int frames){
   Buffer audio(2,frames);ui.engine.process(nullptr,0,audio.getArrayOfWritePointers(),2,frames);
   ui.engine.collect();return audio.getMagnitude(0,frames);
  };
  auto playMidi=[&](int key,bool on){ui.engine.handleIncomingMidiMessage(nullptr,on?MidiMessage::noteOn(1,key,.85f):MidiMessage::noteOff(1,key));};
  Song song;song.bpm=120;song.limit=false;
  auto& t=song.add(external,"Live instrument");int id=t.id,slot=song.next++;String effect;
  for(auto& [key,xml]:ui.catalog){
   auto name=parseDesc(xml).name;
   if(name=="Surge XT")t.instrument=key;
   if(name=="Compressor Stereo")effect=key;
  }
  require(t.instrument.isNotEmpty()&&effect.isNotEmpty(),"Missing test plug-in");
  t.inserts.push_back({effect,"",false,slot});
  auto& c=song.region(t,0,4,"Loop");for(int i=0;i<8;++i)song.note(c,55+i%4,i*.5,.44);
  ui.activate(song);render(block);ui.dock=Studio::instrument;ui.pluginWindow();
  require(ui.nativePanel!=nullptr,"Open instrument editor / "+ui.message);
  auto& host=static_cast<PluginFrame*>(ui.nativePanel.get())->host();
  check(ui.nativePanel&&!ui.nativePanel->isCurrentlyModal()&&ui.nativeLink.processor==ui.engine.live->processorAt(id,0),"Nonmodal editor shares the monitored Surge XT processor");
  if(!ui.typing)host.toggleKeys();host.keyPressed(KeyPress('A',{},0));auto peak=render(16000);
  check(peak>.0001f&&ui.engine.lit[60],"Computer keyboard produces stereo output with instrument editor open");
  ui.release(60);render(512);
  check(!ui.engine.lit[60],"Typing note-off");
  playMidi(65,true);peak=render(12000);check(ui.engine.lit[65]&&peak>.0001f,"MIDI callback reaches instrument while editor is open");
  ui.edit("Channel trim",[&](Song& edit){edit.track(id)->db=-8;});render(128);
  check(ui.nativePanel&&ui.nativeLink.processor==ui.engine.live->processorAt(id,0)&&ui.engine.lit[65],"Live instance survives an unrelated edit with a held key");
  {
   Component browser;host.addAndMakeVisible(browser);browser.enterModalState(false);
   ui.focusLost(Component::focusChangedDirectly);ui.serviceNative();
   auto stillHeld=render(4096);playMidi(70,true);auto response=render(4096);
   bool heard=ui.engine.lit[65]&&ui.engine.lit[70]&&stillHeld>.0001f&&response>.0001f;
   browser.exitModalState(0);playMidi(70,false);render(128);
   check(heard,"Simulated browser focus keeps held MIDI and new notes audible");
  }
  playMidi(65,false);render(128);check(!ui.engine.lit[65],"MIDI note-off reaches the original processor");
  ui.engine.send({Action::play});render(512);
  auto* channel=ui.engine.live->strip(id);
  auto moved=*ui.tr();moved.clips[0].notes[0].at=3.75;
  channel->preview(ui.song,&moved,48000);render(512);
  check(!channel->sounding[55].vel&&channel->playingEvents().back().time==ui.song.frame(4,48000),"Live VST3 drag releases displaced notes and clips their new end");
  channel->preview(ui.song,nullptr,48000);render(512);ui.record();host.keyPressed(KeyPress('D',{},0));render(9000);ui.release(64);render(400);ui.playStop();render(128);ui.timerCallback();render(256);
  check(ui.nativePanel&&ui.region()&&ui.region()->notes.size()==1&&ui.region()->notes[0].pitch==64,"Record and commit played notes without closing the editor");
  ui.closeNative();ui.dock=Studio::effects;ui.fxIndex=0;ui.pluginWindow();
  auto effectInstance=ui.nativeLink.processor;
  check(effectInstance&&effectInstance==ui.engine.live->processorAt(id,slot),"Effect editor shares the live LSP instance");
  int gain=0;while(gain<effectInstance->count()&&!effectInstance->label(gain).equalsIgnoreCase("Input gain"))++gain;
  require(gain<effectInstance->count(),"Missing LSP input gain");
  ui.engine.go(0);ui.playStop();render(2048);auto before=render(10000);
  effectInstance->write(gain,0);render(6000);auto muted=render(5300);
  log.appendText("Input gain test, peaks "+number(before,7)+" and "+number(muted,7)+"\n");
  check(before>.0001&&muted<before*.1f&&ui.engine.running,"Native parameter change affects sound before window close");
  effectInstance->write(gain,.52f);render(4000);auto restored=render(9000);
  check(restored>.0001&&ui.engine.running,"Audio remains running through editor changes");
  ui.syncNative(true);auto session=dir.getChildFile("live.vtxsong");ui.doc.save(session);
  auto saved=SessionIO::read(session);auto loaded=make_unique<Renderer>(saved,48000,ui.catalog,true);
  auto copied=loaded->processorAt(id,slot);
  check(!saved.tracks[0].inserts[0].state.isEmpty()&&std::abs(copied->read(gain)-.52f)<.005f&&copied!=effectInstance,"Save during native editing recalls gain on a separate offline instance");
  ui.edit("Bypass live insert",[&](Song& edit){edit.track(id)->inserts[0].bypass=true;});render(512);
  check(!ui.nativePanel&&ui.engine.running,"Bypass detaches editor safely without stopping transport");
  ui.masterSelected=true;ui.edit("Master insert",[&](Song& edit){edit.inserts.push_back({effect,"",false,edit.next++});});
  render(512);ui.pluginWindow();playMidi(68,true);render(8000);
  check(ui.engine.lit[68]&&ui.nativePanel&&ui.nativeLink.track==0,"Master editor leaves selected MIDI instrument playable");
  playMidi(68,false);ui.nativePanel->closeButtonPressed();ui.timerCallback();render(512);
  check(!ui.nativePanel&&ui.engine.running&&!ui.engine.lit[68],"Closing the native window keeps transport running");
  playMidi(72,true);render(512);ui.focusLost(Component::focusChangedDirectly);render(4096);
  check(ui.engine.running&&ui.engine.lit[72],"Host browser focus without an editor leaves the MIDI stream running");
  playMidi(72,false);render(512);
  // Exercise live slider adjustment with the third-party window closed.
  ui.edit("Restore channel insert",[&](Song& edit){edit.track(id)->inserts[0].bypass=false;});render(256);
  auto* graph=ui.engine.newest;auto effectLive=graph->processorAt(id,slot);
  auto instrumentLive=graph->processorAt(id,0);
  ui.writeFX(id,slot,gain,.30f,false);render(512);
  check(std::abs(effectLive->read(gain)-.30f)<.005f&&graph==ui.engine.live,"Panel motion updates the running VST3 instance before release");
  ui.writeFX(id,slot,gain,.41f,true);render(512);
  auto& settings=ui.tr()->inserts.front().settings;
  check(settings.at(effectLive->parameterKey(gain))==.41f&&graph==ui.engine.live,"Released VST3 value stored without cloning or graph rebuild");
  auto checkpoint=dir.getChildFile("panel.vtxsong");ui.doc.save(checkpoint);
  auto restoredPanel=make_unique<Renderer>(SessionIO::read(checkpoint),48000,ui.catalog,true);
  log.appendText("Recalled normalized value   "+number(restoredPanel->processorAt(id,slot)->read(gain),6)+"\n");
  check(std::abs(restoredPanel->processorAt(id,slot)->read(gain)-.41f)<.005f,"Panel change survives offline session reload");
  ui.playStop();render(256);
  auto started=Time::getMillisecondCounterHiRes();
  for(int i=0;i<64;++i)ui.timingEdit("Timing stress",[&](Song& s){s.track(id)->clips.front().notes[0].at=i/64.;});
  double elapsed=Time::getMillisecondCounterHiRes()-started;
  log.appendText("64 stopped note edits with Surge and LSP   "+number(elapsed,3)+" ms total, excluding paint and audio callbacks\n");
  check(graph==ui.engine.newest&&ui.unscheduled.size()==1,"Stopped note edits queue one timeline and retain the graph");
  ui.playStop();render(256);
  check(ui.unscheduled.empty()&&graph==ui.engine.live&&ui.engine.running,"Restart publishes the updated timeline");
  ui.edit("Add track without reloading processors",[](Song& s){s.add(keys);});render(256);
  check(ui.engine.newest->processorAt(id,slot)==effectLive&&ui.engine.newest->processorAt(id,0)==instrumentLive,"Unrelated track creation retains live Surge XT and LSP processors");
  // The first insert is missing and a second instrument is unavailable.
  // Every available processor must retain its own slot and keep playing.
  Song partial=song;auto synth=partial.tracks[0].instrument;
  auto offlineId="v3-"+Uuid().toString();int lost=partial.next++;
  auto& rack=partial.tracks[0].inserts;
  rack.insert(rack.begin(),Fx{offlineId,"keep",false,lost});
  auto& bad=partial.add(external,"Unregistered");bad.instrument="v3-"+Uuid().toString();int silent=bad.id;
  describePlugins(partial,ui.catalog);
  auto repair=dir.getChildFile("repair.vtxsong");SessionIO::write(repair,partial);
  ui.doc.dirty=false;ui.openFile(repair);render(512);
  auto* mixed=ui.engine.live;
  check(ui.unavailable(lost)&&ui.unavailable(silent)&&!ui.unavailable(id)&&!ui.safeMode&&ui.doc.file==File{}&&ui.protectedSource==repair,
    "Missing plug-ins isolate their own slots in a protected repair copy");
  check(!mixed->processorAt(id,lost)&&mixed->processorAt(id,slot)&&mixed->processorAt(id,0)&&!mixed->processorAt(silent,0),
    "Missing insert does not offset the next LSP processor");
  ui.playStop();check(render(12000)>.0001,"Working Surge channel plays through the remaining LSP insert");
  ui.enablePlugins();render(512);
  check(ui.missingPlugins()&&ui.song.track(id)->inserts[0].state=="keep"&&render(8000)>.0001,"Retry retains offline state and healthy audio");
  ui.playStop();render(512);
  bool blocked=false;
  try{auto strict=make_unique<Renderer>(partial,48000,ui.catalog,true,false,nullptr,nullptr,true);}
  catch(const std::exception&){blocked=true;}
  check(blocked,"Offline render rejects an incomplete session");
  Song relocated=song;describePlugins(relocated,ui.catalog);
  auto prior="v3-"+Uuid().toString();
  replaceClass(relocated,synth,prior);
  for(auto& p:relocated.plugins)if(p.id==synth)p.id=prior;
  auto oldFile=dir.getChildFile("relocated.vtxsong");SessionIO::write(oldFile,relocated);
  auto ambiguous=ui.catalog;ambiguous["v3-"+Uuid().toString()]=ui.catalog.at(synth);
  check(!reconnect(relocated,ambiguous)&&relocated.tracks[0].instrument==prior,"Ambiguous install never auto-selects a VST3");
  auto mismatch=relocated;for(auto& p:mismatch.plugins)if(p.id==prior)p.instrument=false;
  check(!reconnect(mismatch,ui.catalog),"A mismatched processor role cannot relink");
  ui.doc.dirty=false;ui.openFile(oldFile);render(512);
  check(ui.song.tracks[0].instrument==synth&&ui.doc.dirty&&!ui.missingPlugins()&&ui.engine.live->processorAt(id,0),
    "Unique registered manufacturer, name, role and class restore a relocated VST3");
  ui.activate(relocated,{},false,true);render(512);
  bool refused=false;try{ui.relink(prior,effect,true);}catch(const std::exception&){refused=true;}
  check(refused&&ui.missingPlugins(),"Repair refuses a different class");
  ui.relink(prior,synth,true);render(512);check(!ui.missingPlugins(),"Explicit repair restores the saved instrument");
  ui.undo(false);render(512);check(ui.missingPlugins()&&ui.song.track(id)->instrument==prior,"Undo restores earlier unresolved state");
  log.appendText(String(checks)+" live editor checks passed\n");return 0;
 }catch(const std::exception& e){log.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
}
