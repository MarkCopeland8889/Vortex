#pragma once
namespace va {
inline void Studio::timerCallback(){
 if(!verify&&typing&&(hasKeyboardFocus(false)||nativePanel||std::any_of(generators.begin(),generators.end(),[](auto& w){return w&&w->hasKeyboardFocus(true);}))){
  auto mods=ModifierKeys::getCurrentModifiersRealtime();
  shiftSustain(mods.isShiftDown()&&!mods.isCommandDown()&&!mods.isAnyMouseButtonDown()&&Process::isForegroundProcess());
 }
 if(int p=engine.lastPad.exchange(-1);p>=0&&tr()&&visiblePad(p,tr()->padSide))padIndex=p;
 if(int last=engine.lastInput.exchange(-1);last>=0&&last<128&&generators[1]&&generators[1]->isVisible()){
  editKey=last;passView[1]=engine.lastChord[last];
 }
 for(auto& window:generators)if(window&&window->isVisible()){if(home)window->setVisible(false);else window->getContentComponent()->repaint();}
 engine.collect();if(engine.running||engine.lost.load())starting=false;
 if(shelf.isVisible())shelf.tick();
 if(nativePanel)attempt([&]{serviceNative();});
 if(drag&&clipGesture()&&moved&&(mouse.x>edgeX-15||mouse.x<split+15)){
  auto before=leftBeat;leftBeat=std::clamp(leftBeat+(mouse.x<split+15?-12:12)/px,0.,100000.);
  if(leftBeat!=before)updateDrag();
 }
 if(drag&&(rangeDrag||marquee||clipGesture()||gesture==reorderTracks)&&moved&&(mouse.y<143||mouse.y>rowsBottom-14)){
  int prev=scrollY;
  scrollY=std::clamp(prev+(mouse.y<143?-10:10),0,std::max(0,rowTop((int)song.tracks.size())+prev-rowsBottom+28));
  if(marquee)downAt.y+=prev-scrollY;
  if(scrollY!=prev)attempt([&]{drag(mouse.x-downAt.x,mouse.y-downAt.y,false);});
 }
 if(scanner){
  scanner->poll();
  if(scanner->finished||scanner->stopped){
   bool retry=scanner->ok&&!scanner->stopped&&missingPlugins()&&!recordRequest&&!home&&!safeMode;
   say(scanner->stopped?"Scan cancelled":scanner->status);scanner.reset();
   if(retry)attempt([&]{enablePlugins();});
  }
 }
 if(engine.lost.exchange(false)){armed=false;releaseKeys();say("Audio device changed");}
 if(engine.newest&&std::abs(engine.newest->rate-engine.hz.load())>.1&&!recordRequest)attempt([&]{rebuild();});
 if(engine.done.exchange(false)){
  releaseKeys();
  recordRequest=false;armed=false;
  attempt([&]{
   timingEdit("Recorded take",[&](Song& s){engine.take.put(s);s.extendCycle(s.length());});
   if(auto* t=song.track(engine.take.dest))select(t->id,t->clips.back().id);
   if(engine.take.full)say("Capture limit reached. The completed portion was saved.");
  });
 }
 if(job&&job->done){say(job->error.isEmpty()?"Exported "+job->dest.getFullPathName():job->error);job.reset();}
 if(autosaveCountdown>0&&!recordRequest&&!drag&&!home&&--autosaveCountdown==0&&doc.dirty){
  attempt([&]{describePlugins(song,catalog);SessionIO::write(doc.recovery(),song,doc.revision);savedRev=doc.revision;});
 }

 if(!drag&&engine.running&&!home&&beatX(engine.beat)>=edgeX&&edgeX>split)leftBeat=song.startOf(song.atBeat(engine.beat).barAt(engine.beat));
 if(!drag&&engine.running&&engine.loop&&engine.beat<leftBeat-.02)leftBeat=std::min(maxLeft(),song.loopA);
 if(!home)repaint();
 if(detached&&detached->isVisible()){if(home)detached->setVisible(false);else detached->getContentComponent()->repaint();}
}
inline void Studio::loadCatalog(){
 stockCatalog(catalog);
 if(!verify&&previousData().isDirectory()&&!previousData().isSymbolicLink()&&!previousData().getParentDirectory().isSymbolicLink())readRegistrations(catalog,previousData().getChildFile("Plug-ins"));
 if(registrations!=File{})readRegistrations(catalog,registrations);
}
inline void Studio::scan(bool){
 if(scanner){scanner->stop();return;}
 FileChooser fc("Select trusted VST3 files",File("C:/Program Files/Common Files/VST3"),"*.vst3");
 if(!fc.browseForMultipleFilesToOpen())return;
 auto list=fc.getResults();
 scanner=make_unique<ScanQueue>(catalog,dataRoot().getChildFile("Plug-ins"),vector<File>(list.begin(),list.end()));
}
inline void Studio::scans(){
 if(scanner){scanner->stop();return;}
 auto dir=dataRoot().getChildFile("Plug-ins");
 int action=menu({"Select VST3 files...","Select a VST3 bundle folder...","Rescan registered plug-ins","Retry failed files","List registered classes","Import registrations from another Vortex build...","Repair plug-ins..."});
 if(action<0)return;if(!action){scan(false);return;}
 vector<File> paths;
 if(action==6){repairMenu();return;}
 if(action==5){
  FileChooser fc("Select a trusted Vortex StudioData/Plug-ins folder",dataRoot());
  if(!fc.browseForDirectory())return;
  Catalog selected;readRegistrations(selected,fc.getResult());
  for(auto& [id,xml]:selected)if(installed(selected,id))paths.emplace_back(parseDesc(xml).fileOrIdentifier);
  require(!paths.empty(),"No installed VST3s found in that registration folder");
  if(!AlertWindow::showOkCancelBox(MessageBoxIconType::QuestionIcon,"Rescan trusted plug-ins?",
      "Vortex will scan the installed files for "+String(int(paths.size()))+" registered classes. Continue only with your own trusted folder.","Rescan","Cancel",this))return;
 }
 if(action==1){
  FileChooser fc("Select a .vst3 bundle",File("C:/Program Files/Common Files/VST3"));
  if(!fc.browseForDirectory())return;
  require(fc.getResult().hasFileExtension("vst3"),"Choose a specific .vst3 bundle");
  paths.push_back(fc.getResult());
 }
 if(action==2)for(auto& [key,xml]:catalog)paths.emplace_back(parseDesc(xml).fileOrIdentifier);
 if(action==3){StringArray failed;auto f=ScanQueue::failList(dir);if(f.existsAsFile())failed.addLines(f.loadFileAsString());for(auto& p:failed)if(File::isAbsolutePath(p))paths.emplace_back(p);}
 if(action==4){
  StringArray lines;
  for(auto& [key,xml]:catalog){auto d=parseDesc(xml);lines.add(d.name+"   /   "+d.manufacturerName+(d.isInstrument?"   /   Instrument":"   /   FX"));}
  if(lines.isEmpty())say("Select VST3 files to add your first plug-in");else{lines.sortNatural();menu(lines);}
  return;
 }
 scanner=make_unique<ScanQueue>(catalog,dir,paths);
}
inline void Studio::insertFX(){
 require(!safeMode,"Enable plug-ins in the project menu before adding effects");
 require(masterSelected||tr(),"Select a track");
 PopupMenu menu;std::map<String,PopupMenu> groups;StringArray names;
 for(auto name:{eqID,dynamicsID}){names.add(name);menu.addItem(names.size(),name);}
 menu.addSeparator();
 for(auto& z:bank){names.add(z.name);groups[z.group].addItem(names.size(),z.name);}
 for(auto& [name,sub]:groups)menu.addSubMenu(name,sub);
 menu.addSeparator();
 std::map<String,vector<std::pair<String,String>>> makers; // Group portable and user-selected VST3 effects by publisher.
 for(auto& [id,desc]:catalog){auto d=parseDesc(desc);if(!d.isInstrument)makers[d.manufacturerName].push_back({d.name,id});}
 for(auto& [maker,list]:makers){
  std::sort(list.begin(),list.end());PopupMenu sub;
  std::map<String,PopupMenu> byLetter;
  for(auto& [title,id]:list){names.add(id);auto letter=title.fromFirstOccurrenceOf("LSP ",false,true).substring(0,1);
   (list.size()>40?byLetter[letter.isEmpty()?title.substring(0,1):letter]:sub).addItem(names.size(),title);}
  for(auto& [letter,m]:byLetter)sub.addSubMenu(letter,m);menu.addSubMenu(maker=="LSP VST3"?String("Linux Studio Plugins (LSP)"):maker+"  /  VST3",sub);
 }
 menu.addItem(9999,"Scan a VST3 file...");
 if(copiedFX)menu.addItem(9998,"Paste insert");
 int i=menu.show();if(!i)return;if(i==9998){insertAction(5);return;}if(i==9999){scan(false);return;}
 Fx target{names[i-1]};
 edit("Inserted effect",[&](Song& s){auto& v=masterSelected?s.inserts:s.track(selected)->inserts;target.id=s.next++;v.push_back(target);fxIndex=(int)v.size()-1;});
 dock=effects;scrollFX=0;
}
inline void Studio::fileMenu(){
 int i=menu({"Projects","New song     Ctrl+N","Open...     Ctrl+O","Save     Ctrl+S","Save as...     Ctrl+Shift+S","Rename song","-","Import audio or MIDI","Bounce or export...","-","Audio & MIDI","Reset workspace","About Vortex","Exit","-","Open a safe copy...",safeMode?"Enable plug-ins":"Suspend plug-ins","Repair plug-ins...","Reload audio engine"});
 switch(i){
 case 0:if(discard()){if(engine.monitor.load())setMonitor(0);closeNative(false);doc.dirty=false;engine.send({Action::stop});refreshFiles();showLibrary(false);home=true;}break;
 case 1:make(3);break;
 case 2:openFile();break;
 case 3:case 4:save(i==4);break;
 case 5:{auto n=input("Song name",song.name);if(n.isNotEmpty())edit("Renamed song",[&](Song& s){s.name=n;});break;}
 case 7:importFile();break;
 case 8:bounceMenu();break;
 case 10:audioSettings();break;
 case 11:split=255;bottom=400;heights.clear();zoom=1;scrollY=0;leftBeat=0;showLibrary(false);dock=piano;break;
 case 12:AlertWindow::showMessageBox(MessageBoxIconType::InfoIcon,"Vortex","Version 0.5.0  /  Windows preview\n\nSpace    Play or stop\nX    Mixer     R    Record     S    Split\nCtrl+D    Duplicate selection\nDouble-click an empty lane to draw a region.\nRight-click a track or clip for more actions.\n\nAudio tools by JUCE, Granite and Airwindows.","Done",this);break;
 case 13:JUCEApplication::getInstance()->systemRequestedQuit();break;
 case 15:openFile({},true);break;
 case 17:repairMenu();break;
 case 18:if(safeMode)enablePlugins();else enablePlugins(true);break;
 case 16:if(safeMode)enablePlugins();
  else{
   require(!recordRequest,"Finish recording first");
   syncNative(true);auto suspended=make_unique<Renderer>(song,engine.hz.load(),catalog,false,true);
   safeMode=true;publish(std::move(suspended));say("Plug-ins suspended. Saved settings retained.");
  }break;
 }
}
inline void Studio::addTrack(int type){
 String instrumentId;
 if(type<0){
  StringArray items=sounds;items.set(external,"VST3 instrument...");
  items.remove(singularity);items.insert(0,sounds[singularity]);type=menu(items);
  if(type<0)return;type=type?type-1:singularity;
 }
 if(type==bankSound){pickBank(true);return;}
 if(type==sampler){importFile({},true);return;}
 String title;
 if(type==external){
  require(!safeMode,"Enable plug-ins in the project menu before adding a VST3");
  StringArray ids,items;
  for(auto& [id,xml]:catalog){auto d=parseDesc(xml);if(d.isInstrument){items.add(d.name);ids.add(id);}}
  items.add("Scan a VST3 instrument...");
  int k=menu(items);if(k<0)return;if(k==ids.size()){scan(true);return;}
  instrumentId=ids[k];title=items[k];
 }
 int id=0;
 edit("Added "+sounds[type],[&](Song& s){auto& t=s.add(type,title);if(type==kit)t.factory=false;t.instrument=instrumentId;id=t.id;});
 select(id);ensureTrack();dock=type==wave?detail:instrument;
}
inline void Studio::routing(int id){
 auto* t=song.track(id);if(!t)return;
 StringArray actions{"Trim     "+number(t->trim)+" dB",t->polarity?"Polarity     inverted":"Polarity     normal"};
 if(t->sound!=group){
  actions.add(t->sendBus?"Send to     "+song.track(t->sendBus)->name:"Add send to group...");
  if(t->sendBus){actions.add("Send gain     "+number(t->sendDb)+" dB");actions.add("Send pan     "+number(t->sendPan*100,0));actions.add(t->preSend?"Tap     pre-fader":"Tap     post-fader");}
  else {actions.add("-");actions.add("-");actions.add("-");}
  actions.add(t->ghost?"Restore main output":"Use as silent key only");
  if(t->side)actions.add(t->postKey?"Key     post-fader":"Key     pre-fader");
 }
 int op=menu(actions);if(op<0)return;
 int target=0;float v=0;bool makeBus=false;
 if(op==2){
  vector<int> ids{0};StringArray opts{"Off"};
  for(auto& z:song.tracks)if(z.sound==group&&z.id!=t->parent){opts.add(z.name);ids.push_back(z.id);}
  opts.add("Create a return group");
  int k=menu(opts);if(k<0)return;makeBus=k==ids.size();if(!makeBus)target=ids[k];
 }
 if(op==0||op==3||op==4){
  String value=input(op==0?"Trim in dB":op==3?"Send gain in dB":"Send pan -100 to 100",number(op==0?t->trim:op==3?t->sendDb:t->sendPan*100));
  if(value.isEmpty())return;v=value.getFloatValue();
 }
 edit("Channel routing",[&](Song& s){
  if(makeBus){auto& g=s.add(group,"FX return");g.db=0;target=g.id;}
  auto& ch=*s.track(id);if(op==0)ch.trim=v;if(op==1)ch.polarity=!ch.polarity;
  if(op==2)ch.sendBus=target;if(op==3)ch.sendDb=v;if(op==4)ch.sendPan=v/100;
  if(op==5)ch.preSend=!ch.preSend;if(op==6)ch.ghost=!ch.ghost;if(op==7)ch.postKey=!ch.postKey;
 });
}
inline void Studio::trackMenu(){
 if(!tr())return;
 int choice=menu({"Rename","Track color","Duplicate track","Move up","Move down","Route to group...","-","Insert effect","Choose automation...","Clear automation","-","Delete track","-","Channel routing and sends...",tr()->unpitched?"Include in project transpose":"Fixed pitch (drums / triggers)"});
 if(choice<0)return;
 if(choice==13){routing(selected);return;}
 if(choice==7){insertFX();return;}if(choice==8){automation=true;pickTarget(selected);return;}
 auto label=tr()->name;int choice2=-1;
 if(choice==0){label=input("Track name",label);if(label.isEmpty())return;}
 if(choice==1){choice2=menu({"Lilac","Mint","Blue","Apricot","Rose","Sky","Lime","Orchid","Ocean","Lavender"},tr()->colour);if(choice2<0)return;}
 if(choice==5){StringArray groups{"Master"};vector<int> ids{0};for(auto& t:song.tracks)if(t.sound==group&&t.id!=selected){groups.add(t.name);ids.push_back(t.id);}
  int x=menu(groups);if(x<0)return;choice2=ids[x];
 }
 if(choice==11&&!AlertWindow::showOkCancelBox(MessageBoxIconType::QuestionIcon,"Remove "+label+"?","Any group members will be kept. This edit can be undone.","Remove","Cancel",this))return;
 int nextId=0;
 edit("Edited track",[&](Song& s){
  auto* t=s.track(selected);auto i=s.index(selected);
  if(choice==14)t->unpitched=!t->unpitched;
  if(choice==0)t->name=label;
  if(choice==1)t->colour=choice2;
  if(choice==2){
   auto clone=*t;clone.id=nextId=s.next++;clone.name+=" copy";for(auto& c:clone.clips)s.ids(c);
   for(auto& f:clone.inserts){
    String prefix="fx."+String(f.id)+".";f.id=s.next++;
    for(auto& a:clone.lanes.lanes)if(a.target.startsWith(prefix))a.target="fx."+String(f.id)+"."+a.target.substring(prefix.length());
   }
   s.tracks.insert(s.tracks.begin()+i+1,clone);
  }
  if(choice==3&&i>0)std::swap(s.tracks[i],s.tracks[i-1]);
  if(choice==4&&i+1<(int)s.tracks.size())std::swap(s.tracks[i],s.tracks[i+1]);
  if(choice==5)regroup(s,{selected},choice2,int(s.tracks.size()));
  if(choice==9){t->curve.clear();t->lanes.lanes.clear();}
  if(choice==11){
   auto unkey=[&](vector<Fx>& list){for(auto& f:list)if(f.name==dynamicsID){
    auto config=CurveFX::decode(f.state);if(config.key==selected){config.key=0;f.bypass=true;f.state=config.encode();}
   }};
   unkey(s.inserts);
   for(auto& child:s.tracks){unkey(child.inserts);if(child.side==selected)child.side=0;if(child.sendBus==selected)child.sendBus=0;if(child.parent==selected)child.parent=t->parent;}
   s.tracks.erase(s.tracks.begin()+i);
  }
 });
 if(nextId)select(nextId);
}
inline void Studio::blankRegion(double at){
 require(tr()&&tr()->midi(),"Add an instrument track to draw notes");
 int id=0;timingEdit("New MIDI region",[&](Song& s){auto& c=s.region(*s.track(selected),snap(at),s.atBeat(snap(at)).bar(),tr()->name);id=c.id;s.extendCycle(c.end());});
 select(selected,id);dock=piano;
}
inline void Studio::changeKey(){
 int k=menu(keyNames,song.key);if(k<0)return;
 int mode=menu({"Major","Minor"},song.minor);if(mode<0)return;
 int diff=(k-song.key+18)%12-6;
 int i=menu({"Change key label only","Transpose pitched MIDI by "+String(diff)+" semitones"});
 if(i<0)return;
 edit("Changed song key",[&](Song& s){
  s.key=k;s.minor=mode!=0;
  if(i)for(auto& t:s.tracks)if(t.midi()&&t.sound!=kit&&(t.sound<kick||t.sound>hats))
   for(auto& c:t.clips)for(auto& n:c.notes)n.pitch+=diff;
 });
}
inline void Studio::splitClip(){
 require(region(),"Select a clip");timingEdit("Split region",[&](Song& s){s.split(*s.track(selected),focused,engine.beat);});
}
inline void Studio::erase(){
 if(noteFocus&&region()&&!region()->audio&&notes.empty())return;
 if(noteFocus&&!notes.empty()&&region()){timingEdit("Removed notes",[&](Song& s){std::erase_if(s.track(selected)->clip(focused)->notes,[&](Note n){return notes.count(n.id)>0;});});notes.clear();return;}
 if(regions.empty())return;
 std::set<int> affected;
 for(auto& t:song.tracks)for(auto& c:t.clips)if(regions.count(c.id))affected.insert(t.id);
 timingEdit("Removed regions",[&](Song& s){for(auto& t:s.tracks)std::erase_if(t.clips,[&](auto& c){return regions.count(c.id)>0;});},affected);notes.clear();regions.clear();focused=0;
}
inline void Studio::copy(bool cut){
 require(region()||!regions.empty(),"Select a region first");copiedNotes.clear();copied.reset();copiedBatch.clear();
 if(noteFocus&&region()&&!notes.empty()){for(auto n:region()->notes)if(notes.count(n.id))copiedNotes.push_back(n);}
 else if(regions.size()>1||!region()){
  int i=0;for(auto& t:song.tracks){
   for(auto& c:t.clips)if(regions.count(c.id))copiedBatch.push_back({i-song.index(selected),c,song.duration(c)});
   ++i;
  }
 }else {copied=*region();copiedSeconds=song.duration(*region());}
 if(cut)erase();else say("Copied selection");
}
inline void Studio::paste(bool duplicate){
 if(duplicate)copy(false);
 require(tr(),"Select a destination");
 if(!copiedNotes.empty()&&region()&&!region()->audio){
  double first=1.e12,last=0;for(auto n:copiedNotes){first=std::min(n.at,first);last=std::max(last,n.at+n.len);}
  double offset=duplicate?last-first:noteSnap(engine.beat-region()->at)-first;std::set<int> next;
  timingEdit("Pasted notes",[&](Song& s){auto& c=*s.track(selected)->clip(focused);
   for(auto n:copiedNotes){n.at+=offset;n.id=s.next++;next.insert(n.id);c.notes.push_back(n);c.len=std::max(c.len,n.at+n.len);}
  });notes=next;noteFocus=true;return;
 }
 if(!copiedBatch.empty()){
  double first=1.e12,last=0;for(auto& p:copiedBatch){first=std::min(first,p.clip.at);last=std::max(last,p.clip.end());}
  double delta=(duplicate?last:snap(engine.beat))-first;std::set<int> ids;int focus=0,track=selected;
  std::set<int> affected;for(auto& p:copiedBatch){int i=song.index(selected)+p.offset;if(i>=0&&i<int(song.tracks.size()))affected.insert(song.tracks[i].id);}
  timingEdit("Pasted regions",[&](Song& s){
   for(auto& p:copiedBatch){
    auto dest=s.index(selected)+p.offset;auto c=p.clip;require(dest>=0&&dest<(int)s.tracks.size(),"More destination tracks needed");
    auto& t=s.tracks[dest];require(t.sound!=group&&t.midi()!=bool(c.audio),"Choose compatible destination tracks");
    s.ids(c);c.at+=delta;if(c.audio)c.len=s.audioBeats(c.at,p.duration);ids.insert(c.id);
    if(!focus||t.id==selected){focus=c.id;track=t.id;}
    t.clips.push_back(c);s.extendCycle(c.end());
   }
  },affected);
  select(track,focus);regions=std::move(ids);return;
 }
 require(copied&&tr()->sound!=group&&tr()->midi()!=bool(copied->audio),"Choose a compatible track or region");
 int id=0;timingEdit("Pasted region",[&](Song& s){auto c=*copied;s.ids(c);id=c.id;auto duration=c.audio?(copiedSeconds>0?copiedSeconds:s.duration(c)):0;c.at=duplicate?copied->end():snap(engine.beat);if(c.audio)c.len=s.audioBeats(c.at,duration);
  s.track(selected)->clips.push_back(c);s.extendCycle(c.end());});select(selected,id);
}
inline void Studio::clipMenu(){
 if(!region())return;
 int i=menu({"Open editor","Rename","Copy","Cut","Duplicate","Split here","Quantize to grid","Transpose...","Save to library","Delete"});
 if(i==0)dock=region()->audio?detail:piano;
 if(i==1){auto name=input("Region name",region()->name);if(name.isNotEmpty())edit("Renamed region",[&](Song& s){s.track(selected)->clip(focused)->name=name;});}
 if(i==2||i==3)copy(i==3);if(i==4)paste(true);if(i==5)splitClip();
 if(i==6)quantize();
 if(i==7){auto v=input("Transpose semitones","0");if(v.isNotEmpty())transpose(v.getIntValue(),true);}
 if(i==8){
  auto dir=dataRoot().getChildFile("Library").getChildFile(song.uid);dir.createDirectory();
  auto f=dir.getNonexistentChildFile(File::createLegalFileName(region()->name),region()->audio?".wav":".mid");
  Song s=song;s.tracks={*tr()};auto& t=s.tracks.front();t.clips={*region()};auto timing=s.atBeat(region()->at);auto seconds=s.duration(t.clips[0]);s.sections.clear();s.bpm=timing.tempo;s.num=timing.num;s.den=timing.den;t.clips[0].at=0;if(t.clips[0].audio)t.clips[0].len=s.audioBeats(0,seconds);t.side=t.parent=t.sendBus=0;t.trim=0;t.polarity=false;t.mute=t.ghost=false;t.inserts.clear();s.inserts.clear();s.limit=false;s.master=t.db=0;t.pan=0;t.curve.clear();
  if(region()->audio){auto r=make_unique<Renderer>(s,engine.hz.load(),catalog,true);bounce(*r,f,t.clips[0].len,0);}
  else writeMidi(s,f);refreshFiles();say("Saved "+f.getFileName()+" in Library");
 }
 if(i==9)erase();
}
inline vector<int> Studio::shapeNotes(int key,int row,int spread){
 auto shape=voicings[row];bool extend=buildChords&&row>=3;
 return shape.voices==1?vector<int>{key}:harmony(key,song.key,song.minor,shape.voices+int(extend),spread,inversions,shape.doubleRoot||extend);
}
inline vector<int> Studio::pitchesFor(int key){
 if(!tr()||!tr()->pitched())return {key};
 auto pitches=shapeNotes(key,voicing,inversion);
 for(auto& n:pitches)n+=engine.transpose.load();
 std::erase_if(pitches,[](int n){return n<0||n>127;});
 return pitches;
}
inline void Studio::syncPlay(bool dirty){
 auto& g=song.generator;
 if(arp)g.arpSpeed=arp;if(g.strum)g.strumSpeed=g.strum;
 engine.order=g.direction;engine.gate=g.gate;engine.octaves=g.range;engine.swing=g.swing;
 PlayMap m;m.settings=g;
 for(int k=0;k<128;++k){
  auto add=[&](vector<int> pitches,int style){
   auto& chord=m.shapes[k].emplace_back();chord.style=style;
   for(int n:pitches)if(n>=0&&n<128&&chord.count<16)chord.notes[chord.count++]=n;
  };
  if(g.advanced&&g.keys.contains(k)){
   for(auto& v:g.keys.at(k))add(v.custom?v.notes:shapeNotes(k,v.shape,v.spread),v.style);
  }else if(voicing)add(shapeNotes(k,voicing,inversion),0);
 }
 engine.transpose=song.pitchShift;engine.rateA=arp;engine.rateS=g.strum;
 cachedRow=voicing;cachedColumn=inversion;engine.mapKeys(std::move(m));
 if(dirty){doc.dirty=true;autosaveCountdown=35;repaint();}
}
inline void Studio::revoiceHeld(){
 syncPlay(true);
 if(!tr()||!tr()->midi())return;
 for(auto& [key,notes]:held){
  notes=pitchesFor(key);
  engine.send({Action::revoice,liveDest,key,.78f});
 }
}
inline void Studio::press(int key){
 if(!tr()||!tr()->midi()||key<0||key>=128||held.count(key))return;
 if(tr()->sound==kit){if(!visiblePad(key-36,tr()->padSide))return;padIndex=key-36;}
 liveDest=selected;
 if(voicing!=cachedRow||inversion!=cachedColumn||arp!=engine.rateA||song.generator.strum!=engine.rateS)syncPlay();
 held[key]=pitchesFor(key);
 engine.send({Action::trigger,liveDest,key,.78f});
}
inline void Studio::release(int key){
 if(held.erase(key))engine.send({Action::trigger,liveDest,key,0});
}
inline void Studio::releaseKeys(){while(!held.empty())release(held.begin()->first);shiftSustain(false);}
inline void Studio::arpOptions(){
 releaseKeys();
 PopupMenu m,rates,dirs,gates,spans,swings;
 m.addItem(1,"Off",true,!arp);
 int values[]{1,2,4,8,12,16,24,32,64,128};
 for(int i=0;i<10;++i)rates.addItem(10+i,"1/"+String(values[i]),true,arp==values[i]);
 for(int i=0;i<4;++i)dirs.addItem(20+i,StringArray{"Up","Down","Up and down","Shuffled"}[i],true,engine.order==i);
 for(int i=1;i<=3;++i)spans.addItem(30+i,String(i)+" oct",true,engine.octaves==i);
 for(int i=1;i<=5;++i)gates.addItem(40+i,String(20*i)+"%",true,roundToInt(engine.gate.load()*5)==i);
 for(int i=0;i<=5;++i)swings.addItem(50+i,String(50+5*i)+"%",true,roundToInt(engine.swing.load()*10)==i);
 m.addSubMenu("Sync rate",rates);m.addSubMenu("Direction",dirs);m.addSubMenu("Range",spans);m.addSubMenu("Gate",gates);m.addSubMenu("Swing",swings);
 int k=m.show();if(!k)return;
 if(k==1)arp=0;else if(k<20)arp=values[k-10];
 else{if(!arp)arp=8;if(k<30)engine.order=k-20;else if(k<40)engine.octaves=k-30;else if(k<50)engine.gate=.2f*(k-40);else engine.swing=.1f*(k-50);}
 auto& gen=song.generator;
 if(arp){engine.division=arp;gen.strum=0;}
 gen.direction=engine.order;gen.range=engine.octaves;gen.gate=engine.gate;gen.swing=engine.swing;syncPlay(true);
}
inline String typingKeys(){return "AWSEDFTGYHUJKOLP;'";}
inline int Studio::inputKey(int code){
 if(padMode()){
  int n=tr()->padSide,i=padKeys(n).indexOfChar((juce_wchar)code);
  return i<0?-1:36+padSlot(i/n,i%n);
 }
 int i=typingKeys().indexOfChar((juce_wchar)code);
 return i<0?-1:(tr()&&tr()->sound==kit?36:(octave+1)*12)+i;
}
inline bool Studio::keyPressed(const KeyPress& k){
 auto mods=k.getModifiers();int code=k.getKeyCode();bool cmd=mods.isCommandDown(),sh=mods.isShiftDown();
 if(shelf.isVisible()&&shelf.textFocus())return true;
 if(drag&&code==KeyPress::escapeKey){cancelDrag();repaint();return true;}
 if((noteGesture()||clipGesture()||gesture==reorderTracks||gesture==velocityEdit)&&code!=KeyPress::escapeKey)return true;
 if(rideable&&code==KeyPress::returnKey&&riding){completeDrag();return true;}
 if(rideable&&(cmd||(!typing&&code!='K'&&code!=KeyPress::spaceKey&&code!='R')))completeDrag();
 if(home&&!cmd){if(code==KeyPress::returnKey)attempt([&]{make(0);});else return false;return true;}
 attempt([&]{
  bool del=code==KeyPress::deleteKey||code==KeyPress::backspaceKey;
  int op=del?4:!cmd?-1:code=='X'?1:code=='C'?2:code=='D'?3:code=='V'?5:-1;
  if(op>0&&activeCurve.track>=0){pointAction(op);return;}
  if(op>0&&padMode()){padCommand(op);return;}
  if(op>0&&dock==effects){insertAction(op);return;}
  if(cmd){
   if(code=='S')save(sh);else if(code=='O')openFile({},sh);else if(code=='N')make(3);
   else if(code=='Z'||code=='Y')undo(sh||code=='Y');else if(code=='D')paste(true);
   else if(code=='X'||code=='C')copy(code=='X');else if(code=='V')paste();
   else if(code=='A'){if(noteFocus&&region()){for(auto n:region()->notes)notes.insert(n.id);}else for(auto& t:song.tracks)for(auto& c:t.clips)regions.insert(c.id);}
   else if(code=='E')bounceMenu();else if(code=='I')importFile();
   return;
  }
  if(code==KeyPress::escapeKey){releaseKeys();typing=false;
   if(drag){cancelDrag();repaint();return;}
   trackSelection.clear();notes.clear();regions.clear();focused=0;engine.send({Action::panic});return;}
  if(code==KeyPress::spaceKey){playStop();return;}
  if(code==KeyPress::F2Key){setTool(!editTool);return;}
  if(dock==piano&&(code=='1'||code=='2')){setTool(code=='2');return;}
  if(code==KeyPress::homeKey){seek(0);leftBeat=0;return;}
  int key=inputKey(code);
  if(typing&&key>=0&&!mods.isAltDown()){shiftSustain(sh);press(key);return;}
  if(code=='K'){releaseKeys();typing=!typing;if(typing)dock=instrument;}
  if(code=='R')record();if(code=='X'){if(sh)popMixer();else dock=dock==mixer?hidden:mixer;}
  if(code=='A')automation=!automation;
   if(code=='S')splitClip();if(code=='Q'&&region()&&!region()->audio)quantize();
  if(code==KeyPress::deleteKey||code==KeyPress::backspaceKey)erase();
  if(code=='B')showLibrary(!showFiles);
 });repaint();return true;
}
inline bool Studio::keyStateChanged(bool){
 if(!typing){shiftSustain(false);return false;}
 auto mods=ModifierKeys::getCurrentModifiersRealtime();shiftSustain(mods.isShiftDown()&&!mods.isCommandDown()&&!mods.isAnyMouseButtonDown());
 auto map=padMode()?padKeys(tr()->padSide):typingKeys();
 for(int i=0;i<map.length();++i)if(!KeyPress::isKeyCurrentlyDown(map[i]))release(inputKey(map[i]));
 return true;
}
inline void Studio::mouseWheelMove(const MouseEvent& e,const MouseWheelDetails& w){
 if(home||drag)return;float delta=w.deltaY;
 if(e.y>rowsBottom){
  if(dock==piano&&e.x<edgeX){
   if(e.mods.isCommandDown())zoomRoll(e.x,std::pow(1.4,delta*3));
   else if(region()&&(e.mods.isShiftDown()||std::abs(w.deltaX)>std::abs(delta)))panRoll(rollLeft-(w.deltaX?w.deltaX:delta)*region()->len/rollZoom);
   else {scrollFraction+=std::clamp(delta*12.f,-8.f,8.f);int amount=int(scrollFraction);scrollFraction-=amount;keyTop=std::clamp(keyTop+amount,8,127);}
  }
  if(dock==mixer)mixX=std::max(0,mixX-roundToInt(delta*600));
  if(dock==effects)scrollFX=std::max(0,scrollFX-roundToInt(delta*9));
 }else if(e.mods.isCommandDown()){
  auto at=xBeat(e.x);zoom=std::clamp(zoom*std::pow(1.4,delta*3),.4,24.);
  leftBeat=std::max(0.,at-(e.x-split)*32./(zoom*std::max(1,edgeX-split)));
 }else if(e.mods.isShiftDown()||std::abs(w.deltaX)>std::abs(delta)){
  double pixels=std::clamp(double(w.deltaX?w.deltaX:delta)*200.,-90.,90.);
  leftBeat=std::clamp(leftBeat-pixels/px,0.,maxLeft());
 }
 else scrollY=std::max(0,scrollY-roundToInt(delta*350));
 repaint();
}
}
