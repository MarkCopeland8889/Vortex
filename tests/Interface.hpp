#pragma once
#include "../src/Studio.hpp"
namespace va {
inline int verifyInterface(File dir){
 dir.createDirectory();
 auto log=dir.getChildFile("interface.txt");log.replaceWithText("Vortex component tests   /   simulated input\n");
 int total=0;
 try{
  auto app=make_unique<Studio>(true);auto& ui=*app;
  auto check=[&](bool pass,String text){require(pass,text+"   status "+ui.message);log.appendText("PASS "+text+"\n");++total;};
  auto redraw=[&](){auto img=ui.createComponentSnapshot(ui.getLocalBounds());require(img.isValid(),"No image");};
  auto mouse=[&](int x,int y,int dx=0,int dy=0,int clicks=1){
   redraw();
   auto pt=juce::Point<float>(float(x),float(y));auto when=Time::getCurrentTime();
   auto event=[&](int a,int b,bool down){return MouseEvent(Desktop::getInstance().getMainMouseSource(),pt.translated(float(a),float(b)),ModifierKeys(down?ModifierKeys::leftButtonModifier:0),1,0,0,0,0,&ui,&ui,when,pt,when,clicks,dx||dy);};
   ui.mouseDown(event(0,0,true));if(dx||dy)ui.mouseDrag(event(dx,dy,true));ui.mouseUp(event(dx,dy,false));
  };
  auto key=[&](int k,bool cmd=false){ui.keyPressed(KeyPress(k,ModifierKeys(cmd?ModifierKeys::commandModifier:0),0));};
  auto pump=[&](int n=128){ui.engine.process(nullptr,0,nullptr,0,n);ui.timerCallback();};
  mouse(460,250);pump();check(!ui.home&&ui.song.tracks.size()==7,"Open Violet Hours via dashboard");
  mouse(345,29);pump(1000);check(ui.engine.running&&ui.engine.beat>0&&ui.engine.newest->peakL>0,"Transport button produces stereo audio");
  key(KeyPress::spaceKey);pump();check(!ui.engine.running,"Space stops playback");
  mouse(302,32);pump();check(ui.engine.beat==0,"Return to zero");
  int c0=(int)ui.region()->notes.size();
  mouse(124,ui.rowsBottom+73+2*14+5,81);pump();
  check((int)ui.region()->notes.size()==c0+1,"Draw a note on the roll");
  key('Z',true);pump();check((int)ui.region()->notes.size()==c0,"Undo the note edit");key('Y',true);pump();
  check((int)ui.region()->notes.size()==c0+1,"Redo the note edit");
  mouse(370,164+Studio::masterH,0,58);pump();check(ui.selected==ui.song.tracks[1].id&&ui.tr()->clips.size()==5,"Cross-track region move");
  key('Z',true);pump();
  mouse(380,154+Studio::masterH);key('D',true);pump();check(ui.tr()->clips.size()==5,"Duplicate through Ctrl+D");
  key(KeyPress::deleteKey);pump();check(ui.tr()->clips.size()==4,"Delete region through keyboard");
  mouse(465,278+Studio::masterH,0,0,2);pump();check(ui.tr()->clips.size()==4&&ui.region()&&ui.region()->notes.empty(),"Double-click empty lane creates region");
  mouse(88,170+Studio::masterH);pump();check(ui.song.tracks.front().mute,"Track mute via strip");
  mouse(88,170+Studio::masterH);pump();check(!ui.song.tracks.front().mute,"Unmute");
  key('X');redraw();check(ui.dock==Studio::mixer,"Dedicated mixer via X");
  int low=ui.height-26;
  mouse(43,low-100,0,26);pump();check(ui.song.tracks[0].db<-5,"Drag channel fader");
  mouse(ui.edgeX-70,ui.rowsBottom+103);check(ui.dock==Studio::effects&&ui.masterSelected,"Open Granite on master");
  mouse(335,ui.rowsBottom+60);pump();check(!ui.song.limit,"Bypass Granite");
  key('Z',true);pump();check(ui.song.limit,"Undo limiter bypass");
  mouse(101,153+Studio::masterH);key('K');key('S');pump(512);
  check(ui.typing&&ui.engine.lit[62],"S plays D in keyboard focus");
  key(KeyPress::escapeKey);pump();check(!ui.engine.lit[62]&&!ui.typing,"Escape releases held notes");
  ui.engine.go(0);pump();ui.chord=4;key('R');pump();check(ui.recordRequest&&ui.engine.count==4,"R arms one recording with lead-in");
  pump((int)ui.song.frame(ui.song.bar(),48000)-128);ui.press(62);pump(12000);ui.release(62);pump();key(KeyPress::spaceKey);pump();
  check(!ui.recordRequest&&ui.region()&&ui.region()->notes.size()==4,"Commit four generated notes once");
  int track=ui.selected;size_t n=ui.tr()->clips.size();key('Z',true);pump();check(ui.song.track(track)->clips.size()==n-1,"One undo removes complete take");
  ui.addTrack(wave);pump();ui.tap=ui.song.tracks[4].id;ui.engine.go(0);ui.engine.send({Action::play});pump();
  ui.record();pump(8000);ui.playStop();pump();check(ui.region()&&ui.region()->audio&&ui.region()->audio->b.getMagnitude(0,8000)>.005f,"Record mixer output to editable audio");
  mouse(300,ui.rowsBottom+110);pump();check(ui.tr()->sound==sampler&&ui.tr()->sample,"Send audio region to sampler");
  auto path=dir.getChildFile("interface.vtxsong");
  ui.doc.save(path);auto reopen=SessionIO::read(path);check(reopen.tracks.back().sample!=nullptr,"Sampler survives session reload");
  for(auto size:std::array<std::pair<int,int>,3>{{{1024,650},{1366,768},{1920,1080}}}){
   ui.setSize(size.first,size.second);ui.showFiles=true;
   for(int j=0;j<6;++j){ui.dock=(Studio::Dock)j;redraw();}
   check(!ui.hits.empty()&&ui.edgeX>ui.split,"Render six panel states at width "+String(size.first));
  }
  ui.doc.dirty=false;ui.make(2);ui.setSize(1366,768);ui.showFiles=false;redraw();
  auto boxFor=[&](String tip){for(auto& h:ui.hits)if(h.tip.startsWith(tip))return h.area.getCentre();throw std::runtime_error("Missing control "+tip.toStdString());};
  auto point=boxFor("Toggle step");mouse(point.x,point.y);pump(128);
  check(ui.region()&&ui.region()->notes.size()==1&&ui.region()->notes.front().pitch==36,"First drum step creates an editable MIDI pattern");
  mouse(point.x,point.y);pump();check(ui.region()->notes.empty(),"Step toggles off without removing the clip");
  auto second=boxFor("C#2");mouse(second.x,second.y);pump();check(ui.padIndex==1,"Select a different drum pad");
  FloatingConsole detached(ui);detached.setSize(1200,430);auto snapshot=detached.createComponentSnapshot(detached.getLocalBounds());
  check(snapshot.getWidth()==1200&&!ui.hits.empty(),"Detached mixer paints independently of arrangement hit tests");
  ui.doc.dirty=false;
  Song missing;auto& inst=missing.add(external,"Unavailable instrument");inst.instrument="v3-"+Uuid().toString();
  inst.voiceState="opaque-state";auto& part=missing.region(inst,0,1,"Solo");missing.note(part,60,0,.7);
  inst.inserts.push_back({"v3-"+Uuid().toString(),"saved-settings",false,missing.next++});
  missing.inserts.push_back({"PurestGain","",false,missing.next++});
  auto orphan=dir.getChildFile("missing_plugin.vtxsong");SessionIO::write(orphan,missing);
  ui.openFile(orphan);pump();ui.dock=Studio::instrument;redraw();
  check(ui.safeMode&&ui.doc.file==File{}&&ui.doc.dirty&&ui.song.uid!=missing.uid&&ui.protectedSource==orphan,"Unknown VST3 opens a separate safe working copy");
  ui.dock=Studio::effects;redraw();key(KeyPress::spaceKey);pump(1024);
  check(ui.engine.newest->master.fx.empty()&&ui.engine.newest->peakL==0,"Suspended inserts and absent instruments do not load or emit substitute audio");
  ui.edit("Edit offline",[](Song& s){s.tracks.front().clips.front().notes.front().pitch=68;});pump();
  auto saved=dir.getChildFile("safe_edit.vtxsong");ui.doc.save(saved);auto recovered=SessionIO::read(saved);
  check(recovered.tracks[0].voiceState=="opaque-state"&&recovered.tracks[0].inserts[0].state=="saved-settings"&&recovered.tracks[0].clips[0].notes[0].pitch==68&&SessionIO::read(orphan).tracks[0].clips[0].notes[0].pitch==60,"Editing a safe copy retains native state and original MIDI");
  ui.attempt([&]{ui.enablePlugins();});check(ui.safeMode,"Unsuccessful restore keeps the safe graph");
  ui.openFile(path,true);pump();check(ui.safeMode&&ui.tr()!=nullptr,"Explicit safe open of saved sampler session");
  ui.enablePlugins();pump();check(!ui.safeMode,"Restore the graph after safe open");
  log.appendText(String(total)+" interface checks passed\n");return 0;
 }catch(const std::exception& e){log.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
// The hardware path runs the demo in the callback but sends only zeros to the device.
struct SilentDevice final:AudioIODeviceCallback {
 Transport host;
 void audioDeviceAboutToStart(AudioIODevice* d)override{host.audioDeviceAboutToStart(d);}
 void audioDeviceStopped()override{host.audioDeviceStopped();}
 void audioDeviceIOCallbackWithContext(const float*const*,int,float*const* outputs,int channels,int n,const AudioIODeviceCallbackContext& context)override{
  host.audioDeviceIOCallbackWithContext(nullptr,0,outputs,channels,n,context);
  for(int i=0;i<channels;++i)if(outputs[i])FloatVectorOperations::clear(outputs[i],n);
 }
};
inline int verifyDevice(File dir){
 dir.createDirectory();auto log=dir.getChildFile("device.txt");log.replaceWithText("Vortex silent output-only hardware check\n");
 auto check=make_unique<SilentDevice>();AudioDeviceManager devices;
 auto error=devices.initialiseWithDefaultDevices(0,2);
 auto* d=devices.getCurrentAudioDevice();if(!d||error.isNotEmpty()){log.appendText("Unavailable  "+error+"\n");return 2;}
 log.appendText(devices.getCurrentAudioDeviceType()+"  "+d->getName()+"  "+String(d->getCurrentSampleRate())+" Hz   buffer "+String(d->getCurrentBufferSizeSamples())+"   output latency "+String(d->getOutputLatencyInSamples())+"\n");
 auto& t=check->host;
 t.publish(make_unique<Renderer>(example(),d->getCurrentSampleRate()));
 t.send({Action::play});devices.addAudioCallback(check.get());
 for(int i=0;i<40;++i)MessageManager::getInstance()->runDispatchLoopUntil(50);
 auto peak=t.newest->peakL.load();auto cursor=t.beat.load();
 log.appendText("callbacks "+String(t.callbacks.load())+"   cursor "+number(cursor,4)+" beats   peak before silent output "+number(peak,6)+"   worst ms "+number(t.worstMs,4)+"   late "+String(t.misses.load())+"\n");
 devices.removeAudioCallback(check.get());devices.closeAudioDevice();
 bool ok=t.callbacks>1&&cursor>0&&peak>0;
 log.appendText(ok?"PASS start, render silently, stop and close\n":"Incomplete device check\n");return ok?0:1;
}
}
