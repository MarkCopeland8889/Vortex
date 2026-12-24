#pragma once
#include "Ink.hpp"
#include "SpectrumWindow.hpp"
#include "../singularity/Panel.hpp"
#include "Scanner.hpp"
#include "LibraryPane.hpp"
namespace va {
struct Studio final:Component,Timer,FileDragAndDropTarget,TooltipClient {
 enum Dock{piano,instrument,mixer,effects,detail,hidden};
 using Cursor=MouseCursor::StandardCursorType;
 struct Hit{Box area;String tip;Fn fn;Cursor cursor=MouseCursor::NormalCursor;};
 Cursor dragShape=MouseCursor::NormalCursor;
 enum Gesture{idle,moveNotes,trimLeft,trimRight,drawNote,lasso,velocityEdit,moveClips,trimClip,trimStart,reorderTracks};
 Gesture gesture=idle;
 Note pencil{};
 double motionBeats=0;
 int motionPitch=0,previewTrack=0;
 // A drag owns the displayed positions until it commits or is cancelled.
 std::map<int,Track> clipDraft;
 vector<int> visualOrder;
 int visualIndex(int index)const{return visualOrder.empty()?index:visualOrder[index];}
 bool clipGesture()const{return gesture==moveClips||gesture==trimClip||gesture==trimStart;}
 void trackDrag(int id,int index,bool grouped);
 void regionDrag(int id,int cid,Gesture kind);
 std::set<int> unscheduled;
 bool starting=false;
 void scheduleDirty(){
  if(unscheduled.empty())return;
  auto& graph=*engine.newest;
  for(int id:unscheduled)if(auto* channel=graph.strip(id))channel->preview(song,song.track(id),graph.rate);
  graph.playLength=song.length();graph.cycleEnd=song.loopB;
  unscheduled.clear();
 }
 void refreshTimelines(const std::set<int>& ids){
  unscheduled.insert(ids.begin(),ids.end());
  if(engine.running||starting||recordRequest)scheduleDirty();
 }
 template<class F>void timingEdit(String name,F f,std::set<int> ids={}){
  require(!recordRequest,"Finish the current take first");
  if(ids.empty())ids.insert(selected);
  doc.edit(name,f);doc.past.back().timeline=ids;refreshTimelines(ids);previewTrack=0;clipDraft.clear();
  reconcile();autosaveCountdown=35;say(name);
 }
 bool noteGesture()const{return gesture==moveNotes||gesture==trimLeft||gesture==trimRight;}
 Note movingNote(Note,const Region&)const;
 void updateMotion(const Note&,double,int,bool);
 void endPreview(){
  std::set<int> restore;
  if(previewTrack)restore.insert(previewTrack);
  for(auto& [id,t]:clipDraft)restore.insert(id);
  clipDraft.clear();visualOrder.clear();dragIntoPad=dragIntoGroup=folderHover=0;dropLine=-1;choosingCycle=false;padPreview.reset();
  if(!restore.empty()&&engine.newest)refreshTimelines(restore);
  previewTrack=0;motionBeats=0;motionPitch=0;
 }
 int auditionKey=-1,auditionTrack=0;
 void audition(int key){
  if(key==auditionKey)return;
  if(auditionKey>=0)engine.note(auditionTrack,auditionKey,0);
  auditionKey=key;auditionTrack=selected;
  if(key>=0)engine.note(auditionTrack,key,.72f);
 }
 // A click follows the pointer until the next click. A held drag commits on release.
 bool rideable=false,riding=false;
 Fn rollback;
 Box sliderBox;
 float sliderPreview=0;
 void follow(Fn onCancel={}){rideable=true;rollback=std::move(onCancel);dragShape=MouseCursor::NoCursor;}
 void cancelDrag(){auto restore=std::move(rollback);rollback={};riding=rideable=false;sliderBox={};if(restore)restore();curvePreview.reset();curveBox=false;endPreview();drag=nullptr;gesture=idle;rangeDrag=marquee=false;audition(-1);setMouseCursor(MouseCursor::NormalCursor);}
 void updateDrag(){
  if(drag)attempt([&]{drag(mouse.x-downAt.x,mouse.y-downAt.y,false);});
  repaint();
 }
 void completeDrag(){
  auto final=std::move(drag);drag=nullptr;riding=rideable=false;sliderBox={};
  if(final)try{final(mouse.x-downAt.x,mouse.y-downAt.y,true);}catch(const std::exception& e){if(rollback)rollback();say(e.what());}
  rollback={};endPreview();gesture=idle;audition(-1);setMouseCursor(hoverCursor());repaint();
 }
 Cursor hoverCursor()const{
  for(auto i=hits.rbegin();i!=hits.rend();++i)if(i->area.contains(mouse))return i->cursor;
  return MouseCursor::NormalCursor;
 }
 struct Export {
  unique_ptr<Renderer> r;File dest;double length;
  std::thread thread;std::atomic<float> progress{0};std::atomic<bool> done{false},cancel{false};String error;
  Export(unique_ptr<Renderer> renderer,File file,double duration,int depth,double from,double tail,bool stems):r(std::move(renderer)),dest(file),length(duration){
   thread=std::thread([this,depth,from,tail,stems]{try{
    if(stems){
     vector<std::pair<Id,File>> files;int i=0;
     for(auto& t:r->song.tracks)if(!t.parent){
      if(!r->strip(t.id)->audible)continue;
      auto name=String(++i).paddedLeft('0',2)+" "+File::createLegalFileName(t.name)+" (pre-master).wav";
      files.emplace_back(t.id,dest.getChildFile(name));
     }
     require(!files.empty(),"No audible outputs to export");
     renderStems(*r,files,from,length,tail,cancel,progress);
    }else bounce(*r,dest,length,tail,&progress,&cancel,depth,from);
   }catch(const std::exception& e){error=e.what();}done=true;});
  }
  ~Export(){cancel=true;if(thread.joinable())thread.join();}
 };
 Document doc;Song& song=doc.song;
 Catalog catalog;File registrations; Transport engine; AudioDeviceManager devices;
 unique_ptr<Export> job;
 unique_ptr<ScanQueue> scanner;
 unique_ptr<TooltipWindow> tips;
 unique_ptr<DocumentWindow> detached,nativePanel;
 EditorLink nativeLink;
 std::atomic<bool> nativeDirty{false};bool closingPanel=false,wasFront=true;
 int nativeDebounce=0;
 void syncNative(bool force=false);
 void closeNative(bool capture=true);
 void serviceNative();
 void publish(unique_ptr<Renderer> graph){
  if(nativePanel&&graph->processorAt(nativeLink.track,nativeLink.slot)!=nativeLink.processor)closeNative(false);
  engine.publish(std::move(graph));unscheduled.clear();
 }
 void popMixer();
 vector<Hit> hits;
 juce::Point<int> mouse{-1,-1},downAt;
 bool right=false,twice=false,shift=false,control=false,moved=false,offline=false;
 Drag drag;
 int selected=0,focused=0,fxIndex=0;
 std::set<int> notes,regions,trackSelection;
 int anchorTrack=0,channelWidth=92;int& gridSize=song.generator.grid;
 bool& inversions=song.generator.rotate;bool layoutSnap=true,rollSnap=true,rangeDrag=false,marquee=false;
 double rollGrid=.25,rollZoom=1,rollLeft=0,quantGrid=.25,quantStrength=1,quantSwing=0;
 int quantMode=0;bool quantAll=false;
 std::map<int,String> targetKeys;
 static constexpr int masterH=46,automationH=66;
 void drawLane(Graphics&,int,int,RGB);
 void pickTarget(int);
 void gainBar(Graphics&,Box,int,RGB);
 void magnet(Graphics&,Box,bool&);
 void openSignature();
 void openSpectrum(int channel,int slot);
 void pickDetector(int channel,int slot);
 void quantize();
 void legato(int mode=-1);
 void transpose(int,bool);
 void quantOptions();
 void changeOctave(int);
 void zoomRoll(int,double);
 void panRoll(double left);
 void fitRoll();
 void mouseMagnify(const MouseEvent&,float)override;
 void rangeSelect(int,int,const std::set<int>&);
 void selectBox(std::set<int>);
 const vector<Target>& targetsFor(int id){return id?engine.newest->strip(id)->mod.targets:engine.newest->mod.targets;}
 static Automation& automations(Song& s,int id){return id?s.track(id)->lanes:s.lanes;}
 static double rounded(double v,double size){return std::max(0.,size<=0?v:std::round(v/size)*size);}
 double alignTime(double v,double unit,double base,double limit=100000,double low=0)const;
 double noteSnap(double v,double limit=100000){
  return alignTime(v,rollSnap?rollGrid:0,region()?region()->at:0.,limit);
 }
 Note dragResult(Note n,const Region& c,Gesture kind,double beats,int semitones)const;
 static String gridName(double value);
 void chooseGrid(double& value);
 int synthPage=0,padIndex=0,patternPage=0;
 void drawPads(Graphics&,Box);
 void chooseSound();
 void pickBank(bool add);
 void applySound(SoundChoice,bool);
 struct Voicing {const char* label;int voices;bool doubleRoot=false;};
 // The menu and pad share an order. The two four-voice rows sound different.
 static constexpr Voicing voicings[]={
  {"Single note",1,false},{"Triad",3,false},{"1-3-5-1",4,true},{"Seventh",4,false},
  {"Ninth",5,false},{"Eleventh",6,false},{"Thirteenth",7,false},{"8 voices",8,false},
  {"9 voices",9,false},{"10 voices",10,false},{"11 voices",11,false},{"12 voices",12,false},{"13 voices",13,false}
 };
 static constexpr int maxRows=int(std::size(voicings))-1;
 int octave=4,velocity=100;int &voicing=song.generator.voicing,&inversion=song.generator.inversion,&arp=song.generator.arp;
 bool editTool=false;
 float padX=-1,padY=-1;
 bool& buildChords=song.generator.build;
 int cachedRow=-1,cachedColumn=-1;bool pedalHeld=false;
 void shiftSustain(bool on){if(on!=pedalHeld){pedalHeld=on;engine.send({Action::shiftPedal,0,0,on?1.f:0.f});}}
 vector<int> shapeNotes(int,int,int);
 void syncPlay(bool dirty=false);
 bool padMode(){return tr()&&tr()->sound==kit&&dock==instrument;}
 int inputKey(int);
 bool alt=false;

 String voicingName(int n)const{
  if(!buildChords||n<3)return voicings[n].label;
  if(n>=7)return String(voicings[n].voices+1)+" voices";
  return String(voicings[n].label)+" + 8ve";
 }
 vector<int> pitchesFor(int key);
 void revoiceHeld();
 void drawPerformance(Graphics&,int,int,int);
 void drawPlayTools(Graphics&,Box);
 void setTranspose(int);
 void setVelocity(int,bool);
 void setTool(bool);
 void setMonitor(int);
 void monitorMenu();
 int previousBuffer=0,requestedBuffer=0,monitorQuality=1;
 String bufferDevice;
 String setBuffer(int);
 void restoreBuffer();
 static float faderDb(float);
 static float faderPos(float);
 void levelControl(Box,Box,int,float,bool);
 void gainEdit(int,float);
 void writeFX(int,int,int,float,bool);
 void adjustParam(int id,float Track::*key,float v,bool save,String name){
  auto* r=engine.newest->strip(id);if(!r)return;
  if(save){
   require(!recordRequest,"Finish recording first");
   doc.edit(name,[&](Song& s){s.track(id)->*key=v;});autosaveCountdown=35;
  }
  r->mod.adjust(r->t.*key,v);
 }
 int liveDest=0;
 std::map<int,vector<int>> held;bool typing=true;
 bool safeMode=false;
 File protectedSource;
 bool home=true,automation=false,showFiles=false,armed=false,recordRequest=false,masterSelected=false;
 bool noteFocus=false;
 Dock dock=piano;
 int split=255,bottom=400,trackH=58,scrollY=0,mixX=0,keyTop=74,scrollFX=0;
 std::map<int,int> heights;
 double zoom=1,leftBeat=0,grid=.25;
 int rowsBottom=0,width=0,height=0,edgeX=0;double px=0;
 String message="Ready",filter,lastHint;
 double messageAt=0;
 File lastPath;
 vector<File> recent;std::set<String> oldProjects;int recentPage=0;
 LibraryPane shelf;
 void placeShelf(){
  if(home||!showFiles){if(shelf.isVisible())shelf.hide();return;}
  int w=shelf.widthFor(getWidth());shelf.setBounds(getWidth()-w,101,w,std::max(0,getHeight()-127));
  if(!shelf.isVisible())shelf.open();
 }
 void showLibrary(bool open){
  showFiles=open;placeShelf();
  if(!open&&isShowing())grabKeyboardFocus();
  repaint();
 }
 void resized()override{placeShelf();}
 struct ClipCopy{int offset;Region clip;double duration;};
 vector<ClipCopy> copiedBatch;
 double copiedSeconds=0;
 std::optional<Region> copied;vector<Note> copiedNotes;
 std::optional<Fx> copiedFX;
 vector<Envelope> copiedLanes;
 int cutOwner=-1;String cutProject;
 void insertAction(int,int choice=-1);
 #include "EditorState.hpp"
 
 int savedRev=-1,autosaveCountdown=0,tap=0;bool pre=false;
 const bool verify;
 explicit Studio(bool test=false,File registry={}):shelf(engine,test?File{}:dataRoot()),verify(test){
  if(!test)presetRoot=dataRoot().getChildFile("Presets04");
  addChildComponent(shelf);
  shelf.onClose=[this]{showLibrary(false);};
  shelf.onLayout=[this]{placeShelf();repaint();};
  shelf.onFocus=[this]{releaseKeys();};
  shelf.onImport=[this](File path,bool sampler){importFile(path,sampler);};
  shelf.onSong=[this](File path){openFile(path);};
  shelf.onPatch=[this](SoundChoice patch,bool add){applySound(patch,add);};
  setWantsKeyboardFocus(true);setMouseClickGrabsKeyboardFocus(true);setOpaque(true);
  registrations=test?registry:dataRoot().getChildFile("Plug-ins");
  doc.load(example());selectFirst();loadCatalog();
  if(!test){
   tips=make_unique<TooltipWindow>(this,600);
   auto err=devices.initialiseWithDefaultDevices(0,2);
   devices.addAudioCallback(&engine);devices.addMidiInputDeviceCallback({},&engine);
   if(err.isNotEmpty())say(err);
   refreshFiles();startTimerHz(30);
  }
  rebuild();syncPlay();setSize(1450,900);
 }
 ~Studio()override{
  stopTimer();for(auto& p:generators)p.reset();shelf.hide();shelf.web.close();scanner.reset();detached.reset();tips.reset();devices.removeMidiInputDeviceCallback({},&engine);devices.removeAudioCallback(&engine);
  devices.closeAudioDevice();closeNative(false);job.reset();
 }
 void say(String m){message=m;messageAt=Time::getMillisecondCounterHiRes();repaint();}
 template<class F>void attempt(F f){try{f();}catch(const std::exception& e){say(e.what());}}
 Track* tr(){return song.track(selected);}
 Region* region(){auto* t=tr();return t?t->clip(focused):nullptr;}
 void selectFirst(){
  trackSelection.clear();anchorTrack=0;rollZoom=1;rollLeft=0;targetKeys.clear();
  selected=song.tracks.empty()?0:song.tracks.front().id;engine.selected=selected;focused=0;notes.clear();regions.clear();
  if(tr()&&!tr()->clips.empty()){focused=tr()->clips.front().id;regions.insert(focused);}
  masterSelected=false;fxIndex=0;noteFocus=false;tap=0;
 }
 void select(int id,int clip=0,bool plus=false){
  if(recordRequest&&selected!=id)return;
  trackSelection={id};anchorTrack=id;
  bool changing=clip!=focused||id!=selected;if(changing){rollZoom=1;rollLeft=0;}
  if(id!=selected){forgetCurve();releaseKeys();fxIndex=0;armed=false;tap=0;}
  selected=id;engine.selected=id;masterSelected=false;focused=clip;
  if(engine.monitor.load()&&(!tr()||tr()->sound==group)&&!recordRequest)setMonitor(0);notes.clear();noteFocus=false;
  if(!plus)regions.clear();if(clip){if(plus&&regions.count(clip))regions.erase(clip);else regions.insert(clip);}
  if(changing&&clip&&region()&&!region()->notes.empty()){
   auto [a,b]=std::minmax_element(region()->notes.begin(),region()->notes.end(),[](auto x,auto y){return x.pitch<y.pitch;});
   keyTop=std::clamp((a->pitch+b->pitch)/2+std::max(4,(bottom-45)/28),8,127);
  }
  if(clip&&tr()&&tr()->sound==wave)dock=detail;
  if(clip&&tr()&&tr()->midi()&&dock==detail)dock=piano;
 }
 void reconcile(){
  syncPlay();
  if(!tr())selectFirst();
  std::erase_if(trackSelection,[&](int id){return !song.track(id);});
  if(!region()){focused=0;notes.clear();}
  std::erase_if(regions,[&](int id){for(auto& t:song.tracks)if(t.clip(id))return false;return true;});
  engine.selected=selected;
  if(engine.monitor.load()&&(!tr()||tr()->sound==group)&&!recordRequest)setMonitor(0);
 }
 void rebuild(){
  syncNative(true);
  auto r=make_unique<Renderer>(song,engine.hz.load(),catalog,false,safeMode,nullptr,nullptr,true);publish(std::move(r));
 }
 template<class F>void edit(String name,F f){
  require(!recordRequest,"Finish the current take first");syncNative(true);
  unique_ptr<Renderer> built;
  doc.edit(name,[&](Song& s){f(s);built=make_unique<Renderer>(s,engine.hz.load(),catalog,false,safeMode,engine.newest,nativePanel?&nativeLink:nullptr,true);});
  publish(std::move(built));reconcile();autosaveCountdown=35;say(name);
 }
 void undo(bool redo){
  require(!recordRequest,"Finish the current take first");syncNative(true);auto& stack=redo?doc.future:doc.past;
  if(stack.empty()){say(redo?"Nothing to redo":"Nothing to undo");return;}
  if(!stack.back().timeline.empty()){
   auto ids=stack.back().timeline;say(doc.history(redo));refreshTimelines(ids);reconcile();autosaveCountdown=35;return;
  }
  auto built=make_unique<Renderer>(stack.back().before,engine.hz.load(),catalog,false,safeMode,engine.newest,nativePanel?&nativeLink:nullptr,true);
  say(doc.history(redo));publish(std::move(built));reconcile();autosaveCountdown=35;
 }
 // The anchor is a session navigation choice. Traversing a song never dirties it.
 double anchor=-1;
 void seek(double beat){
  if(recordRequest)return;
  beat=std::clamp(beat,0.,100000.);
  if(anchor>=0){anchor=beat;checkAnchorCycle();}
  engine.go(beat);
 }
 void checkAnchorCycle(){
  if(anchor>=0&&engine.loop.load()&&(anchor<song.loopA||anchor>=song.loopB)){
   engine.loop=false;say("Cycle off   /   The anchor is outside the loop");
  }
 }
 void setAnchor(double beat){
  if(recordRequest){say("Finish recording first");return;}
  anchor=beat<0?-1:std::clamp(beat,0.,100000.);
  say(anchor<0?String("Anchor off   /   Space pauses in place"):String("Anchor on   /   Space returns here. Click the ruler to move it."));checkAnchorCycle();
 }
 void playStop(){
  if(engine.running||recordRequest||starting){
   starting=false;releaseKeys();engine.send({Action::stop});
   if(anchor>=0){
    engine.go(anchor);
    if(beatX(anchor)<split||beatX(anchor)>=edgeX)leftBeat=song.startOf(song.atBeat(anchor).barAt(anchor));
   }
   return;
  }
  require(engine.connected||verify,"Open Audio settings and select an output");
  scheduleDirty();checkAnchorCycle();starting=true;
  if(anchor>=0)engine.go(anchor);
  engine.send({Action::play});
 }
 void record(){
  if(recordRequest){engine.send({Action::stop});return;}
  require(engine.connected||verify,"Choose an output device first");auto* t=tr();require(t&&t->sound!=group,"Choose one instrument or audio track");
  if(t->sound==wave&&!tap)require(engine.inputCount.load()>0,"Choose an input in Audio settings or a mixer recording source");
  require(!tap||tap<0||song.track(tap),"Missing recording source");
  require(!tap||t->sound!=wave||!engine.monitor.load(),"Switch off Low latency before recording the mix or another track");
  if(rideable&&!sliderBox.isEmpty())completeDrag();
  const auto room=96000000-song.mediaFrames();
    if(t->sound==wave)require(room>engine.hz.load(),"Less than a second of recording space in this song");
    engine.take.prepare(t->id,t->sound==wave,engine.hz,tap,pre,room);
  scheduleDirty();armed=recordRequest=true;engine.send({Action::record});say("Recording to "+t->name+"   /   Space to finish");
 }
 bool discard(){
  if(recordRequest){say("Finish recording with Space first");return false;}
  try{syncNative(true);}catch(const std::exception& e){say(e.what());return false;}
  if(!doc.dirty)return true;
  int answer=AlertWindow::showYesNoCancelBox(MessageBoxIconType::QuestionIcon,"Save "+song.name+"?","This song has unsaved edits.","Save","Discard","Cancel",this);
  if(answer==1){attempt([&]{save(false);});return !doc.dirty;}return answer==2;
 }
 String pluginName(String id)const{
  if(customFX(id))return id;
  auto it=catalog.find(id);
  if(it!=catalog.end())return parseDesc(it->second).name;
  for(auto& p:song.plugins)if(p.id==id)return p.name;
  return String("Unavailable ")+id.substring(3,11);
 }
 bool missingPlugins()const{return engine.newest&&!engine.newest->unavailable.empty();}
 bool unavailable(int id)const{return engine.newest&&engine.newest->unavailable.contains(id);}
 void repairMenu();
 void relink(String from,String to,bool instrument);
 void enablePlugins(bool reset=false){
  require(!recordRequest,"Finish recording first");
  syncNative(true);loadCatalog();
  Song next=song;
  int moved=reconnect(next,catalog);
  auto ready=make_unique<Renderer>(next,engine.hz.load(),catalog,false,false,
       reset?nullptr:engine.newest,reset||!nativePanel?nullptr:&nativeLink,true);
  if(moved){doc.edit("Reconnected plug-ins",[&](Song& s){s=next;});autosaveCountdown=35;}
  if(reset){releaseKeys();if(engine.monitor.load())setMonitor(0);engine.send({Action::panic});}
  publish(std::move(ready));safeMode=false;
  if(missingPlugins())say(String(int(engine.newest->unavailable.size()))+" offline   /   Project menu > Repair plug-ins");
  else say(reset?"Audio engine reloaded   /   Full mix":"Plug-ins restored from saved settings");
 }
 void activate(Song s,File path={},bool suspended=false,bool recover=false){
  forgetCurve();shelf.stop();
  auto r=make_unique<Renderer>(s,engine.hz.load(),catalog,false,suspended,nullptr,nullptr,recover);
  bool partial=!r->unavailable.empty();
  if(partial){
   s.uid=Uuid().toString();s.name=s.name.substring(0,136)+" (repair copy)";
   r->song.uid=s.uid;r->song.name=s.name;
  }
  safeMode=suspended;protectedSource=partial?path:File{};if(partial)path=File{};tap=0;pre=false;masterSelected=false;
  if(drag)cancelDrag();
  if(engine.monitor.load())setMonitor(0);
  anchor=-1;starting=false;releaseKeys();engine.send({Action::stop});engine.go(0);doc.load(std::move(s),path);publish(std::move(r));
  leftBeat=0;zoom=1;scrollY=mixX=0;heights.clear();selectFirst();home=false;keyTop=71;dock=piano;armed=automation=false;typing=true;syncPlay();engine.send({Action::resetTimes,0,7});padIndex=0;padX=padY=-1;autosaveCountdown=0;if(partial)doc.dirty=true;say("Opened "+song.name);
 }
 String input(String title,String value){
  AlertWindow a(title,"",MessageBoxIconType::NoIcon,this);
  a.addTextEditor("value",value);a.addButton("Apply",1,KeyPress(KeyPress::returnKey));a.addButton("Cancel",0,KeyPress(KeyPress::escapeKey));
  if(auto* e=a.getTextEditor("value"))e->selectAll();
  return a.runModalLoop()?a.getTextEditorContents("value").trim():String{};
 }
 int menu(StringArray items,int checked=-1){
  releaseKeys();PopupMenu m;for(int i=0;i<items.size();++i)if(items[i]=="-")m.addSeparator();else m.addItem(i+1,items[i],true,i==checked);
  return m.show()-1;
 }
 String title(){return (safeMode?String("Safe   "):missingPlugins()?String("Repair   "):String{})+song.name+(doc.dirty?" *":"");}
 static File projects(){return dataRoot().getChildFile("Projects");}
 void collectProjects(File current,File previous){
  recent.clear();oldProjects.clear();recentPage=0;
  recentSongs(current,recent);
  if(previous!=File{}){
   vector<File> old;recentSongs(previous,old);
   for(auto& f:old){oldProjects.insert(f.getFullPathName());if(std::find(recent.begin(),recent.end(),f)==recent.end())recent.push_back(f);}
  }
  std::sort(recent.begin(),recent.end(),[](auto& a,auto& b){return a.getLastModificationTime()>b.getLastModificationTime();});
 }
 void refreshFiles(){
  collectProjects(dataRoot(),verify?File{}:previousData());
  if(shelf.isVisible()&&shelf.current.kind==Place::directory&&shelf.current.path.isAChildOf(dataRoot().getChildFile("Library")))
   shelf.go(shelf.current,false);
 }
 void remember(File path){
  auto f=dataRoot().getChildFile("Recent.txt");dataRoot().createDirectory();
  StringArray a;a.add(path.getFullPathName());if(f.existsAsFile())a.addLines(f.loadFileAsString());a.removeDuplicates(true);
  if(a.size()>40)a.removeRange(40,a.size()-40);f.replaceWithText(a.joinIntoString("\n"));lastPath=path;refreshFiles();
 }
 void save(bool as){
  syncNative(true);
  require(!recordRequest,"Finish the take before saving");
  File f=doc.file;
  if(as||!f.existsAsFile()){
   auto base=projects().getChildFile(File::createLegalFileName(song.name));base.createDirectory();
   FileChooser fc("Save Vortex song",base.getChildFile(File::createLegalFileName(song.name)+".vtxsong"),"*.vtxsong");
   if(!fc.browseForFileToSave(true))return;
   f=fc.getResult().withFileExtension("vtxsong");
  }
  require(f!=protectedSource&&!f.isAChildOf(previousData())&&(!f.existsAsFile()||(!previousSong(f)&&SessionIO::currentVersion(f))),"Choose another name to keep the original intact");
  if(f.existsAsFile()){
   auto backup=f.getSiblingFile("Backups");backup.createDirectory();
   require(f.copyFileTo(backup.getChildFile(f.getFileNameWithoutExtension()+"-"+String(Time::currentTimeMillis())+".vtxbackup")),"Cannot create backup");
  }
  describePlugins(song,catalog);doc.save(f);autosaveCountdown=0;remember(f);say("Saved "+f.getFullPathName());
 }
 void openFile(File f={},bool suspended=false){
  if(f==File()){
   projects().createDirectory();FileChooser fc("Open song",projects(),"*.vtxsong;*.vtxbackup");if(!fc.browseForFileToOpen())return;f=fc.getResult();
  }
  if(!discard())return;
  bool backup=f.hasFileExtension("vtxbackup");
  bool legacy=false;auto s=SessionIO::read(f,&legacy);legacy|=!verify&&previousSong(f);bool recovery=f.getFileName()=="Autosave.vtxsong"||backup;
  loadCatalog();
  int moved=suspended?0:reconnect(s,catalog);
  const bool copy=recovery||suspended||legacy;
  if(copy)s.uid=Uuid().toString();
  if(suspended)s.name=s.name.substring(0,136)+" (safe copy)";
  activate(std::move(s),copy?File{}:f,suspended,true);
  if(missingPlugins()){
   protectedSource=f;doc.dirty=true;
   say("Repair copy   /   "+String(int(engine.newest->unavailable.size()))+" offline. Use Repair plug-ins to reconnect.");
  }else if(copy){
   protectedSource=f;doc.dirty=true;
   say(suspended?"Plug-ins offline. Scan missing files and use Enable plug-ins in the project menu.":legacy?"Opened a 0.4 copy. Save to a new 0.5 project.":"Recovered a copy. Save to a new project.");
  }else{if(!verify)remember(f);if(moved){doc.dirty=true;say("Reconnected moved plug-ins   /   Save to remember the new locations");}}
 }
 void make(int kind){
  if(!discard())return;
  if(kind==0){activate(example());return;}
  Song s;if(kind==1){s.add(keys);s.add(wave,"Vocal");}if(kind==2){s.add(kit);s.add(bass);s.add(lead);s.bpm=120;}
  if(kind==3)s.add(keys);
  activate(std::move(s));dock=instrument;
 }
 void bounceMenu(){
  syncNative(true);
  if(job){job->cancel=true;return;}
  auto i=menu({"WAV     24-bit stereo","WAV     16-bit stereo","WAV     32-bit float","FLAC   24-bit stereo","MIDI    All instruments","Stems   32-bit WAV before master"});
  if(i<0)return;
  require(!missingPlugins()||i==4,"Repair or bypass offline plug-ins before exporting audio");
  require(!safeMode||i==4,"Enable plug-ins in the project menu before exporting audio. MIDI is available.");
  auto dir=dataRoot().getChildFile("Exports");dir.createDirectory();
  String ext=i==3?"flac":i==4?"mid":"wav";String name=File::createLegalFileName(song.name);
  double from=0,length=song.length(),tail=1.25,rate=engine.hz.load();
  if(i!=4){
   auto range=menu({"Full song with tail","Cycle range, exact length","Full song, no tail","Full song with 6 second tail"});
   if(range<0)return;
   if(range==1){from=song.loopA;length=song.loopB-song.loopA;tail=0;}
   if(range==2)tail=0;if(range==3)tail=6;
   int choice=menu({"Device rate    "+number(rate,0)+" Hz","44.1 kHz","48 kHz","96 kHz"});
   if(choice<0)return;if(choice)rate=std::array<double,4>{rate,44100,48000,96000}[choice];
  }
  File file;
  if(i==5){
   FileChooser fc("Choose a folder for stems",dir);if(!fc.browseForDirectory())return;
   file=fc.getResult().getNonexistentChildFile(name+" - stems","");
   require(file.createDirectory().wasOk(),"Cannot create stems folder");
  }else{
   FileChooser fc("Export "+ext.toUpperCase(),dir.getChildFile(name+"."+ext),"*."+ext);
   if(!fc.browseForFileToSave(true))return;file=fc.getResult().withFileExtension(ext);
  }
  if(i==4){writeMidi(song,file);say("Exported "+file.getFullPathName());return;}
  Song copy=song;
  if(i==5){copy.limit=false;copy.master=0;copy.inserts.clear();}
  job=make_unique<Export>(make_unique<Renderer>(copy,rate,catalog,true),file,length,i==1?16:i==2||i==5?32:24,from,tail,i==5);
 }
 void importFile(File file={},bool asSample=false){
  if(file==File()){
   auto dir=dataRoot().getChildFile("Library");dir.createDirectory();
   FileChooser fc("Import into Vortex",dir,asSample?"*.wav;*.flac;*.aif;*.aiff;*.mp3":"*.wav;*.flac;*.aif;*.aiff;*.mp3;*.mid;*.midi");
   if(!fc.browseForFileToOpen())return;file=fc.getResult();
  }
  double at=snap(engine.beat);int id=0,clip=0;
  if(file.hasFileExtension("mid;midi")){
   edit("Imported MIDI",[&](Song& s){auto i=s.tracks.size();importMidi(s,file,at);id=s.tracks[i].id;clip=s.tracks[i].clips[0].id;});
  }else{
   auto audio=readSound(file);auto name=file.getFileNameWithoutExtension().substring(0,80);
   edit("Imported "+name,[&](Song& s){
    if(asSample){auto& t=s.add(sampler,name);t.sample=audio;id=t.id;return;}
    auto& t=tr()&&tr()->sound==wave?*s.track(selected):s.add(wave,name);
    auto& c=s.region(t,at,s.audioBeats(at,audio->seconds()),name);c.audio=audio;clip=c.id;id=t.id;
    s.extendCycle(std::ceil(c.end()/s.bar())*s.bar());
   });
  }
  select(id,clip);if(asSample)dock=instrument;ensureTrack();home=false;
 }
 void audioSettings(){
  if(recordRequest){say("Finish recording before changing devices");return;}
  if(engine.monitor.load())setMonitor(0);
  engine.send({Action::stop});
  AudioDeviceSelectorComponent choices(devices,0,2,1,2,true,false,true,false);
  choices.setSize(520,435);
  DialogWindow::showModalDialog("Audio & MIDI",&choices,this,panel,true,true,false);
  rebuild();say("Audio settings updated");
 }
 void timerCallback()override;
 void loadCatalog();
 void scan(bool asInstrument);void scans();
 void pluginWindow();
 void insertFX();
 void fileMenu();
 void addTrack(int type=-1);
 void trackMenu();
 void routing(int);
 void clipMenu();
 void changeKey();
 void blankRegion(double);
 void erase();
 void copy(bool cut=false);
 void paste(bool duplicate=false);
 void splitClip();
 void press(int key); // Generates either a single pitch or the current chord.
 void release(int key);
 void releaseKeys();
 void arpOptions();
 bool keyPressed(const KeyPress&)override;
 bool keyStateChanged(bool)override;
 void focusLost(FocusChangeType)override{
  // A menu or preset browser can take focus without ending a performance.
  if(!nativePanel||rideable){releaseKeys();shiftSustain(false);}
  if(gesture!=idle||rideable||riding)cancelDrag();
 }
 bool isInterestedInFileDrag(const StringArray& files)override{return !files.isEmpty()&&File(files[0]).hasFileExtension("wav;flac;mp3;aiff;aif;mid;midi;vtxsong");}
 void filesDropped(const StringArray& files,int x,int y)override{attempt([&]{
  if(padMode()&&y>=rowsBottom+38){droppedPad(File(files[0]),slotAt(x,y)>=0?slotAt(x,y):padIndex);return;}
  for(auto& p:files)if(File(p).hasFileExtension("vtxsong"))openFile(File(p));else importFile(File(p));});}
 double snap(double v)const{return alignTime(v,layoutSnap?grid:0,0);}
 int rowH(int id){return heights.count(id)?heights[id]:trackH;}
 int rowTop(int index){int extra=automation?automationH:0;int y=131-scrollY+masterH+extra;for(int i=0;i<index&&i<(int)song.tracks.size();++i)y+=rowH(song.tracks[visualIndex(i)].id)+extra;return y;}
 int beatX(double b)const{return split+(int)std::lround((b-leftBeat)*px);}
 double xBeat(int x)const{return (x-split)/px+leftBeat;}
 void ensureTrack(){int i=song.index(selected);if(i<0)return;scrollY=std::max(0,scrollY+std::max(0,rowTop(i+1)-rowsBottom));scrollY=std::max(0,scrollY+std::min(0,rowTop(i)-131));}
 void bind(Box b,String hint,Fn fn,Cursor cursor=MouseCursor::NormalCursor){
  if(!b.isEmpty())hits.push_back({b,hint,std::move(fn),cursor});
 }
 String getTooltip()override{for(auto i=hits.rbegin();i!=hits.rend();++i)if(i->area.contains(mouse))return i->tip;return {};}
 void button(Graphics&,Box,String,Fn,bool=false,RGB=violet,String={});
 void tool(Graphics&,Box,Icon,String,Fn,bool=false,RGB=white);
 void slider(Graphics&,Box,String,float,float,float,String,std::function<void(float)>,RGB=violet,String={},std::function<void(float)> preview={});
 void paint(Graphics&)override;
 void header(Graphics&);
 void arrangement(Graphics&);
 void drawDock(Graphics&);
 void drawRoll(Graphics&,Box);
 void drawMixer(Graphics&,Box);
 void drawFX(Graphics&,Box);
 void drawSynth(Graphics&,Box);
 void drawAudio(Graphics&,Box);
 void dashboard(Graphics&);
 void mouseDown(const MouseEvent& e)override{
  if(riding){mouse=e.getPosition();if(e.mods.isPopupMenu())cancelDrag();else completeDrag();return;}
  if(shelf.isVisible())shelf.stop();
  if(e.eventComponent==this&&isShowing())grabKeyboardFocus();if(drag)cancelDrag();downAt=mouse=e.getPosition();right=e.mods.isPopupMenu();twice=e.getNumberOfClicks()>=2;alt=e.mods.isAltDown();control=e.mods.isCommandDown();shift=e.mods.isShiftDown();drag=nullptr;moved=false;gesture=idle;dragShape=hoverCursor();
  Fn action;for(auto i=hits.rbegin();i!=hits.rend();++i)if(i->area.contains(mouse)){action=i->fn;break;}
  if(action){curveTouched=false;attempt(action);if(!curveTouched)forgetCurve();}if(drag){if(rideable)updateDrag();setMouseCursor(dragShape);}repaint();
 }
 void mouseMove(const MouseEvent& e)override{mouse=e.getPosition();if(riding){moved=true;updateDrag();}setMouseCursor(drag?dragShape:hoverCursor());repaint();}
 void mouseExit(const MouseEvent&)override{if(!drag){mouse={-1,-1};setMouseCursor(MouseCursor::NormalCursor);}repaint();}
 void mouseDrag(const MouseEvent& e)override{
  mouse=e.getPosition();moved|=e.getDistanceFromDragStart()>(noteGesture()||clipGesture()||rideable?0:3);updateDrag();
 }
 void mouseUp(const MouseEvent& e)override{
  mouse=e.getPosition();if(noteGesture()||clipGesture()||rideable)moved|=mouse!=downAt;
  if(drag&&rideable&&!moved){riding=true;setMouseCursor(MouseCursor::NoCursor);repaint();return;}
  completeDrag();
 }
 void mouseWheelMove(const MouseEvent&,const MouseWheelDetails&)override;
};
}
#include "Presets.hpp"
#include "Performance.hpp"
#include "PadEditor.hpp"
#include "Moves.hpp"
#include "Curves.hpp"
#include "Interaction.hpp"
#include "Recovery.hpp"
#include "Commands.hpp"
#include "Arrange.hpp"
#include "Editors.hpp"
#include "MixWindow.hpp"
#include "PatternWindows.hpp"
#include "NativeWindow.hpp"
