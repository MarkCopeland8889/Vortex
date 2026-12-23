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
  auto mouse=[&](int x,int y,int dx=0,int dy=0,int clicks=1,int mods=0){
   redraw();
   auto pt=juce::Point<float>(float(x),float(y));auto when=Time::getCurrentTime();
   auto event=[&](int a,int b,bool down){return MouseEvent(Desktop::getInstance().getMainMouseSource(),pt.translated(float(a),float(b)),ModifierKeys(mods|(down?ModifierKeys::leftButtonModifier:0)),1,0,0,0,0,&ui,&ui,when,pt,when,clicks,dx||dy);};
   ui.mouseDown(event(0,0,true));if(dx||dy)ui.mouseDrag(event(dx,dy,true));ui.mouseUp(event(dx,dy,false));
  };
  auto key=[&](int k,bool cmd=false){ui.keyPressed(KeyPress(k,ModifierKeys(cmd?ModifierKeys::commandModifier:0),0));};
  auto pump=[&](int n=128){ui.engine.process(nullptr,0,nullptr,0,n);ui.timerCallback();};
  mouse(460,250);pump();check(!ui.home&&ui.song.tracks.size()==7,"Open Violet Hours via dashboard");
  mouse(345,29);pump(1000);check(ui.engine.running&&ui.engine.beat>0&&ui.engine.newest->peakL>0,"Transport button produces stereo audio");
  key(KeyPress::spaceKey);pump();check(!ui.engine.running,"Space stops playback");
  mouse(302,32);pump();check(ui.engine.beat==0,"Return to zero");
  key('2');int c0=(int)ui.region()->notes.size();
  mouse(124,ui.rowsBottom+123+2*14+5,81);pump();
  check((int)ui.region()->notes.size()==c0+1,"Draw a note on the roll");
  key('Z',true);pump();check((int)ui.region()->notes.size()==c0,"Undo the note edit");key('Y',true);pump();
  check((int)ui.region()->notes.size()==c0+1,"Redo the note edit");
  key('1');mouse(370,164+Studio::masterH,0,58);pump();check(ui.selected==ui.song.tracks[1].id&&ui.tr()->clips.size()==5,"Cross-track region move");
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
  mouse(101,153+Studio::masterH);key('S');pump(512);
  check(ui.typing&&ui.engine.lit[62],"S plays D in keyboard focus");
  key(KeyPress::escapeKey);pump();check(!ui.engine.lit[62]&&!ui.typing,"Escape releases held notes");
  ui.engine.go(0);pump();ui.voicing=3;key('R');pump();check(ui.recordRequest&&ui.engine.count==4,"R arms one recording with lead-in");
  pump((int)ui.song.frame(ui.song.bar(),48000)-128);ui.press(62);pump(12000);ui.release(62);pump();key(KeyPress::spaceKey);pump();
  check(!ui.recordRequest&&ui.region()&&ui.region()->notes.size()==4,"Commit four generated notes once");
  int track=ui.selected;size_t n=ui.tr()->clips.size();key('Z',true);pump();check(ui.song.track(track)->clips.size()==n-1,"One undo removes complete take");
  ui.addTrack(wave);pump();ui.tap=ui.song.tracks[4].id;ui.engine.go(0);ui.engine.send({Action::play});pump();
  ui.record();pump(8000);ui.playStop();pump();check(ui.region()&&ui.region()->audio&&ui.region()->audio->b.getMagnitude(0,8000)>.005f,"Record mixer output to editable audio");
  mouse(300,ui.rowsBottom+110);pump();check(ui.tr()->sound==sampler&&ui.tr()->sample,"Send audio region to sampler");
  auto path=dir.getChildFile("interface.vtxsong");
  ui.doc.save(path);auto reopen=SessionIO::read(path);check(reopen.tracks.back().sample!=nullptr,"Sampler survives session reload");
  for(auto size:std::array<std::pair<int,int>,3>{{{1024,650},{1366,768},{1920,1080}}}){
   ui.setSize(size.first,size.second);ui.showLibrary(true);
   for(int j=0;j<6;++j){ui.dock=(Studio::Dock)j;redraw();}
   check(!ui.hits.empty()&&ui.edgeX>ui.split,"Render six panel states at width "+String(size.first));
  }
  ui.doc.dirty=false;ui.make(2);ui.setSize(1366,768);ui.showLibrary(false);redraw();
  auto boxFor=[&](String tip){for(auto& h:ui.hits)if(h.tip.startsWith(tip))return h.area.getCentre();throw std::runtime_error("Missing control "+tip.toStdString());};
  ui.changeGrid(6);redraw();check(ui.tr()->padSide==6&&ui.inputKey(']')==71,"Expanded grid includes final pad");
  ui.changeGrid(4);redraw();check(ui.tr()->padSide==4&&ui.inputKey('1')==36,"MIDI layout restores first pad");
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
  check(!ui.safeMode&&ui.missingPlugins()&&ui.doc.file==File{}&&ui.doc.dirty&&ui.song.uid!=missing.uid&&ui.protectedSource==orphan,"Unknown VST3 opens a separate repair copy");
  ui.dock=Studio::effects;redraw();key(KeyPress::spaceKey);pump(1024);
  check(ui.engine.newest->master.fx.size()==1&&ui.engine.newest->peakL==0,"Absent instrument stays silent while a healthy master effect remains loaded");
  ui.edit("Edit offline",[](Song& s){s.tracks.front().clips.front().notes.front().pitch=68;});pump();
  auto saved=dir.getChildFile("safe_edit.vtxsong");ui.doc.save(saved);auto recovered=SessionIO::read(saved);
  check(recovered.tracks[0].voiceState=="opaque-state"&&recovered.tracks[0].inserts[0].state=="saved-settings"&&recovered.tracks[0].clips[0].notes[0].pitch==68&&SessionIO::read(orphan).tracks[0].clips[0].notes[0].pitch==60,"Editing a safe copy retains native state and original MIDI");
  ui.attempt([&]{ui.enablePlugins();});check(!ui.safeMode&&ui.missingPlugins(),"Unsuccessful restore keeps the repair graph");
  ui.openFile(path,true);pump();check(ui.safeMode&&ui.tr()!=nullptr,"Explicit safe open of saved sampler session");
  ui.enablePlugins();pump();check(!ui.safeMode,"Restore the graph after safe open");
  ui.doc.dirty=false;ui.make(0);ui.setSize(1450,960);ui.showLibrary(false);ui.bottom=295;redraw();pump();
  int first=ui.selected;
  mouse(165,112);redraw();check(ui.automation&&ui.rowTop(0)==131+Studio::masterH+Studio::automationH,"Automation button and first Master lane");
  auto& fields=ui.targetsFor(first);
  check(fields.size()>20&&fields[0].key=="volume"&&fields[1].key=="pan"&&fields[2].section=="Channel"&&ui.targetsFor(0).at(2).key=="tempo","Track parameter order and master tempo");
  ui.targetKeys[first]="s.tone";
  int y=ui.rowTop(0)+ui.trackH;
  mouse(ui.beatX(2),y+14);pump();auto* lane=ui.tr()->lanes.find("s.tone");
  check(lane&&lane->points.size()==1&&lane->points[0].at==2,"Draw filter automation while regions are visible");
  mouse(ui.beatX(2),y+14,ui.beatX(4)-ui.beatX(2),25);pump();lane=ui.tr()->lanes.find("s.tone");
  check(lane->points.size()==1&&lane->points[0].at==4&&lane->points[0].db<.5f,"Drag point in time and value");
  ui.typing=false;key('A');redraw();check(!ui.automation,"Hide lanes without disabling playback");
  mouse(19,ui.rowTop(0)+16,0,ui.trackH*4);check(ui.trackSelection.size()==5&&ui.regions.size()>=16,"Drag over track numbers for a range");
  int regionCount=(int)ui.regions.size();key('D',true);pump();check(ui.regions.size()==regionCount&&ui.song.tracks.front().clips.size()==8,"Duplicate a multi-track selection");key('Z',true);pump();
  mouse(337,ui.rowTop(2)+17,460,-100);check(ui.regions.size()>=4,"Drag an empty lane to marquee across tracks");
  mouse(125,152);check(ui.masterSelected&&ui.dock==Studio::effects,"Master opens inserts from the arrangement");
  ui.select(first,ui.song.tracks[0].clips[0].id);ui.dock=Studio::piano;redraw();
  float db=ui.tr()->db;
  mouse(195,ui.rowTop(0)+37,20,0,1,ModifierKeys::shiftModifier);pump();
  check(std::abs(ui.tr()->db-db-.2f)<.0001f,"Sidebar precision drag changes channel by 0.20 dB");
  key('X');redraw();db=ui.tr()->db;
  mouse(38,ui.height-123,0,10,1,ModifierKeys::shiftModifier);pump();
  check(std::abs(ui.tr()->db-db+.1f)<.0001f&&ui.channelWidth==92,"Narrow fader precision and shared gain");
  key('X');ui.dock=Studio::piano;redraw();
  int py=ui.rowsBottom+55;
  mouse(126,py);check(ui.octave==5&&ui.keyTop>=72,"Piano roll octave up");mouse(24,py);
  mouse(167,py);check(!ui.rollSnap&&ui.layoutSnap,"Independent piano magnet");
  mouse(ui.split+83,82);check(!ui.layoutSnap,"Independent arrangement magnet");
  ui.grid=ui.rollGrid=4./128;mouse(167,py);mouse(ui.split+83,82);
  check(ui.snap(.039)==.03125&&ui.noteSnap(.082)==.09375,"Both magnets support 1/128");
  auto top=ui.keyTop;ui.zoomRoll(762,2);check(ui.rollZoom==2&&ui.rollLeft>0&&ui.keyTop==top,"Piano zoom keeps pitch and centers on pointer");
  ui.quantGrid=.5;ui.quantStrength=.5;ui.quantSwing=.25;ui.quantMode=0;
  auto& ns=ui.region()->notes;ui.notes={ns[2].id};double old=ns[2].at,unmoved=ns[1].at;
  mouse(320,py);pump();check(std::abs(ui.region()->notes[2].at-.5*old)<1.e-6&&ui.region()->notes[1].at==unmoved,"Partial quantization only moves selected notes");
  auto pitch=ui.region()->notes[1].pitch;ui.transpose(3,true);pump();check(ui.region()->notes[1].pitch==pitch+3,"Transpose all across a smaller selection");
  ui.dock=Studio::instrument;ui.gridSize=10;ui.inversions=false;redraw();
  Box pad;for(auto& hit:ui.hits)if(hit.tip.startsWith("Voicing /"))pad=hit.area;
  require(!pad.isEmpty(),"Missing voicing pad");
  auto playRow=[&](int row){
   mouse(pad.getX()+3,pad.getBottom()-1-(2*row+1)*pad.getHeight()/(2*ui.gridSize),1);pump();
   ui.press(60);auto result=ui.held.at(60);ui.release(60);pump();return result;
  };
  ui.song.key=0;ui.song.minor=false;
  check(playRow(0)==vector<int>{60,64,67}&&ui.inversion==0,"First pad row plays the triad");
  check(playRow(1)==vector<int>{60,64,67,72},"Second row doubles the root one octave up");
  check(playRow(2)==vector<int>{60,64,67,71},"Third row plays the seventh");
  check(playRow(3)==vector<int>{60,64,67,71,74},"Ninth follows seventh");
  mouse(pad.getRight()-3,pad.getY()+1,1);pump();check(ui.inversion==9&&ui.voicing==10&&ui.held.empty(),"Ten-column voicing and release");
  ui.gridSize=Studio::maxRows;redraw();
  check(playRow(11).size()==13,"Expanded pad retains the 13-voice chord");
  Song dragSong;dragSong.bpm=120;dragSong.setSection({1,120,3,4});
  auto& dragTrack=dragSong.add(keys,"Drag test");auto& clip=dragSong.region(dragTrack,.125,12,"Offset region");
  dragSong.note(clip,60,2.2,.75);dragSong.note(clip,65,2.282,.5);
  ui.activate(dragSong);pump();ui.rollZoom=3;ui.rollLeft=1.5;ui.keyTop=66;ui.rollGrid=.5;ui.rollSnap=true;redraw();
  auto noteX=[&](double rel){return 74+roundToInt((rel-ui.rollLeft)*(ui.edgeX-74)*ui.rollZoom/ui.region()->len);};
  int noteY=ui.rowsBottom+122+14*(ui.keyTop-60)+6;
  auto over=[&](int x,int y){ui.mouse={x,y};return ui.hoverCursor();};
  key('2');redraw();check(over(noteX(2.2)+2,noteY)==MouseCursor::LeftRightResizeCursor&&over(noteX(2.95)-4,noteY)==MouseCursor::LeftRightResizeCursor,"Horizontal resize cursors on both real MIDI edges");
  key('1');redraw();check(over(noteX(2.45),noteY)==MouseCursor::DraggingHandCursor&&over(220,ui.rowsBottom)==MouseCursor::UpDownResizeCursor,"Move and vertical panel resize cursors");
  mouse(noteX(2.74),noteY,roundToInt(.29*(ui.edgeX-74)/4),-14);pump();
  auto dragged=ui.region()->notes[0];check(dragged.at==2.375&&dragged.pitch==61&&dragged.len==.75&&ui.region()->notes[1].at==2.282,"Zoomed offset clip snaps the note start to the closest project line regardless of grab point");
  key('2');noteY-=14;mouse(noteX(dragged.at+dragged.len)-3,noteY,100,0);pump();
  check(ui.region()->notes[0].at==2.375&&ui.region()->notes[0].len==1.,"Right trim preserves onset and snaps end");
  mouse(noteX(dragged.at)+2,noteY,135,0);pump();dragged=ui.region()->notes[0];
  check(dragged.at==2.875&&dragged.len==.5,"Left trim keeps the end fixed");
  key('1');ui.rollLeft=3.1;redraw();check(over(75,noteY)==MouseCursor::DraggingHandCursor,"Viewport clipping cannot create false resize handles");
  ui.rollGrid=-1;ui.rollLeft=1.5;mouse(noteX(3.1),noteY,110,0);pump();dragged=ui.region()->notes.front();
  check(dragged.at==3.875&&ui.noteSnap(5.8)==6.875&&ui.noteSnap(5.1)==3.875,"Bar snapping follows the 4/4 to 3/4 change");
  ui.rollSnap=false;mouse(noteX(dragged.at+.2),noteY,31,0);pump();
  check(std::abs(ui.region()->notes.front().at-dragged.at-31.*4/(ui.edgeX-74))<1.e-8,"Free drag remains unsnapped at nonzero zoom and scroll");
  Song motion;motion.bpm=120;motion.limit=false;auto& line=motion.add(keys);
  auto& phrase=motion.region(line,0,4,"Motion");motion.note(phrase,60,1,1.5);motion.note(phrase,64,1.125,.5);
  ui.activate(motion);pump();ui.keyTop=66;ui.rollSnap=true;ui.rollGrid=.5;redraw();
  noteY=ui.rowsBottom+122+14*(ui.keyTop-60)+6;
  auto revision=ui.doc.revision;
  auto xx=noteX(1.6);auto origin=juce::Point<float>(float(xx),float(noteY));auto time=Time::getCurrentTime();
  auto motionEvent=[&](double delta,bool held=true){
   return MouseEvent(Desktop::getInstance().getMainMouseSource(),origin.translated(float(roundToInt(delta*(ui.edgeX-74)/4)),0),
    ModifierKeys(held?ModifierKeys::leftButtonModifier:0),1,0,0,0,0,&ui,&ui,time,origin,time,1,delta!=0);
  };
  auto moving=[&](){return ui.movingNote(ui.region()->notes.front(),*ui.region()).at;};
  ui.playStop();pump();ui.mouseDown(motionEvent(0));ui.mouseDrag(motionEvent(1.01));pump();redraw();
  auto* strip=ui.engine.live->strip(ui.selected);
  auto where=[&](){for(auto& e:strip->playingEvents())if(e.key==60&&e.vel>0)return e.time;return Frame(-1);};
  check(moving()==2&&where()==48000&&ui.doc.revision==revision,"Moving the note updates playback before release without creating undo entries");
  ui.mouseDrag(motionEvent(1.21));pump();check(moving()==2&&where()==48000,"Pointer motion within one snap cell keeps the same onset");
  ui.mouseDrag(motionEvent(1.29));pump();check(moving()==2.5&&where()==60000,"Crossing half a grid step switches picture and sound together");
  ui.engine.go(2.5);pump(512);check(ui.engine.newest->peakL>0,"Moved note sounds at the new position while still held");
  key(KeyPress::escapeKey);pump();check(!ui.drag&&ui.doc.revision==revision&&where()==24000,"Escape restores unedited playing events");
  ui.playStop();pump();redraw();
  ui.mouseDown(motionEvent(0));ui.mouseDrag(motionEvent(1.51));ui.mouseUp(motionEvent(2.03,false));pump();
  auto placed=ui.region()->notes.front();
  check(placed.at==3&&placed.len==1.5&&ui.region()->len==4&&ui.doc.revision==revision+1,"Release uses the last pointer position with the original grab offset, leaving a right overhang");
  ui.fitRoll();redraw();
  check(ui.rollZoom<1&&over(noteX(4.2),noteY)==MouseCursor::DraggingHandCursor,"Fit reveals muted note tails that can be grabbed again");
  key('Z',true);pump();ui.fitRoll();check(ui.region()->notes.front().at==1,"One undo restores the entire drag");
  ui.notes={ui.region()->notes[0].id,ui.region()->notes[1].id};
  mouse(noteX(1.6),noteY,roundToInt(-1.5*(ui.edgeX-74)/4));pump();
  check(ui.region()->notes[0].at==-.5&&ui.region()->notes[1].at==-.375&&ui.region()->len==4,"Selection can cross the left edge, keeping internal offsets");
  ui.fitRoll();redraw();check(ui.rollLeft==-.5&&over(noteX(-.25),noteY)==MouseCursor::DraggingHandCursor,"Left overhang stays accessible");
  Song main;main.bpm=120;
  main.add(keys);main.add(keys);int folder=main.add(group).id;
  int voice=main.add(keys).id,answer=main.add(keys).id;
  main.note(main.region(*main.track(voice),6,16,"Phrase"),60,3,1);
  ui.setSize(1450,960);ui.bottom=340;ui.activate(main);ui.engine.loop=true;redraw();pump();
  mouse(91,ui.rowTop(3)+12,0,ui.rowTop(2)-ui.rowTop(3)+12);pump();
  check(ui.song.track(voice)->parent==folder&&ui.trackNumber(voice)=="3.1","Dropping on the center of a folder changes routing and number");
  ui.select(folder);ui.dock=Studio::instrument;redraw();
  int rowY=ui.rowTop(ui.song.index(answer))+15;
  mouse(88,rowY,520,ui.rowsBottom+155-rowY);pump();
  check(ui.song.track(answer)->parent==folder&&ui.trackNumber(answer)=="3.2","Drop on a group's Instrument view keeps the intended folder");
  ui.select(voice,ui.song.track(voice)->clips[0].id);ui.dock=Studio::piano;
  ui.rollLeft=3;ui.rollZoom=2;ui.layoutSnap=true;ui.grid=.25;redraw();
  mouse(74+(ui.edgeX-74)/2,ui.rowsBottom+110);pump();
  check(std::abs(ui.engine.beat-13)<.01,"Piano ruler includes clip offset and horizontal zoom");
  mouse(ui.beatX(24),112,ui.beatX(8)-ui.beatX(24),0);pump();
  check(ui.song.loopA==8&&ui.song.loopB==24&&ui.song.fixedCycle,"Right-to-left drag chooses Cycle bounds");
  mouse(ui.split+168,28);mouse(ui.split+168,28);
  check(ui.engine.loop&&ui.song.loopA==8&&ui.song.loopB==24,"Cycle toggle preserves the selected bars");
  ui.automation=true;ui.scrollY=0;ui.bottom=270;redraw();int firstId=ui.song.tracks[0].id;
  ui.targetKeys[firstId]="pan";
  auto laneY=ui.rowTop(0)+ui.trackH;mouse(ui.beatX(2),laneY+12);mouse(ui.beatX(6),laneY+52);pump();
  mouse(ui.beatX(4),laneY+32,0,-17);pump();
  auto getPan=[&]()->Envelope*{return ui.song.track(firstId)->lanes.find("pan");};
  check(getPan()&&getPan()->points.size()==2&&getPan()->points[0].bend!=0,"Dragging a specific segment bends its interpolation");
  mouse(ui.beatX(1),laneY+5,ui.beatX(7)-ui.beatX(1),55);
  check(ui.pickedPoints.size()==2,"Marquee selects both automation points");
  key('C',true);key(KeyPress::backspaceKey);check(getPan()->points.empty(),"Backspace routes to the automation selection");
  key('V',true);pump();check(getPan()->points.size()==2&&getPan()->points[0].bend!=0,"Paste restores the selected curve");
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
 auto sizes=d->getAvailableBufferSizes();StringArray options;for(int size:sizes)options.add(String(size));
 log.appendText("Device buffers   "+options.joinIntoString(", ")+"\n");
 auto& t=check->host;
 t.publish(make_unique<Renderer>(example(),d->getCurrentSampleRate()));
 t.send({Action::play});devices.addAudioCallback(check.get());
 for(int i=0;i<40;++i)MessageManager::getInstance()->runDispatchLoopUntil(50);
 auto peak=t.newest->peakL.load();auto cursor=t.beat.load();
 log.appendText("callbacks "+String(t.callbacks.load())+"   cursor "+number(cursor,4)+" beats   peak before silent output "+number(peak,6)+"   worst ms "+number(t.worstMs,4)+"   late "+String(t.misses.load())+"\n");
 auto selected=t.newest->song.tracks.front().id;
 t.selected=selected;t.monitor=1;t.quantum=32;t.go(0);
 auto previous=t.callbacks.load();int late=t.misses.load();float high=0;
 for(int i=0;i<20;++i){MessageManager::getInstance()->runDispatchLoopUntil(50);high=std::max(high,t.newest->peakL.load());}
 log.appendText("Direct monitor   32-sample render blocks   device buffer "+String(d->getCurrentBufferSizeSamples())+"   callbacks "+String(t.callbacks.load()-previous)+"   peak "+number(high,6)+"   late "+String(t.misses.load()-late)+"\n");
 devices.removeAudioCallback(check.get());devices.closeAudioDevice();
 bool ok=t.callbacks>previous+1&&cursor>0&&peak>0&&high>0;
 log.appendText(ok?"PASS start, render silently, stop and close\n":"Incomplete device check\n");return ok?0:1;
}
}
