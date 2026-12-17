#pragma once
namespace va {
inline void LibraryPane::showLocations(){
 stop();PopupMenu menu;
 menu.addItem(1,"Open folder...");menu.addItem(10,"Refresh");menu.addItem(2,"This PC");menu.addItem(3,"Sound library");
 menu.addItem(4,"Saved clips");menu.addItem(5,"Downloads");menu.addItem(6,"Music");menu.addItem(7,"Desktop");menu.addItem(8,"Documents");
 if(current.kind==Place::directory)menu.addItem(9,preferences.pinned(current.path)?"Unpin this folder":"Pin this folder");
 if(!preferences.pins.empty()){
  PopupMenu remove;menu.addSeparator();
  for(int i=0;i<int(preferences.pins.size());++i){
   auto path=preferences.pins[i].getFullPathName();menu.addItem(100+i,path);remove.addItem(200+i,path);
  }
  menu.addSubMenu("Unpin",remove);
 }
 int i=menu.show();if(!i)return;
 if(i>=200){preferences.togglePin(preferences.pins[i-200]);return;}
 if(i>=100){go({Place::directory,preferences.pins[i-100]});return;}
 if(i==1){chooseFolder();return;}
 if(i==10){if(current.kind==Place::sounds)presets=soundChoices();go(current,false);return;}
 if(i==2){go({Place::computer});return;}
 if(i==3){go({});return;}
 if(i==9){preferences.togglePin(current.path);return;}
 auto path=i==4?preferences.root.getChildFile("Library"):i==5?downloads:File::getSpecialLocation(
   i==6?File::userMusicDirectory:i==7?File::userDesktopDirectory:File::userDocumentsDirectory);
 if(i==4)path.createDirectory();
 go({Place::directory,path});
}
inline void LibraryPane::showBookmarks(){
 PopupMenu menu,remove;
 for(int i=0;i<int(preferences.marks.size());++i){
  auto title=preferences.marks[i].name;menu.addItem(100+i,title);remove.addItem(300+i,title);
 }
 if(!preferences.marks.empty())menu.addSubMenu("Remove bookmark",remove);
 menu.addSeparator();menu.addItem(1,"Open in default browser");menu.addItem(2,"Copy page address");menu.addItem(3,"Go to Splice");
 menu.addSeparator();menu.addItem(4,"Zoom in");menu.addItem(5,"Zoom out");menu.addItem(6,"Actual size");
 int i=menu.show();if(!i)return;
 auto url=shownUrl.isEmpty()?requestedUrl:shownUrl;
 if(i>=300){preferences.toggleMark({},preferences.marks[i-300].url);return;}
 if(i>=100){visit(preferences.marks[i-100].url);return;}
 if(i==1&&Browser::allowed(url.toWideCharPointer()))URL(url).launchInDefaultBrowser();
 if(i==2)SystemClipboard::copyTextToClipboard(url);
 if(i==3)visit(homeUrl);
 if(i>=4){zoom=std::clamp(i==6?1.:zoom+(i==4?.1:-.1),.4,2.);web.zoom(zoom);}
}
inline void LibraryPane::showFilter(){
 PopupMenu menu;
 if(current.kind==Place::sounds){
  StringArray groups;for(auto& p:presets)groups.addIfNotAlreadyThere(p.family);groups.sortNatural();
  menu.addItem(1,"All families",true,family.isEmpty());
  for(int i=0;i<groups.size();++i)menu.addItem(i+2,groups[i],true,groups[i]==family);
  int choice=menu.show();if(!choice)return;family=choice==1?String{}:groups[choice-2];
 }else{
  int i=0;for(auto name:{"All files","Audio","MIDI","Instruments"}){menu.addItem(i+1,name,true,i==kind);++i;}
  int choice=menu.show();if(!choice)return;kind=choice-1;
 }
 refilter();
}
inline void LibraryPane::drawTabs(Graphics& g){
 int w=getWidth();box(g,{0,0,w,43},deck);
 int interval=std::min(114,(w-53)/3);
 for(int i=0;i<3;++i){
  auto name=StringArray{"Files","AI","Browser"}[i];Box item{10+i*interval,2,interval,39};
  auto ink=tab==i?violet:item.contains(pointer)?white:quiet;
  int mark=item.getCentreX()-(i==2?38:i==1?18:27);
  if(i==0)icon(g,{mark,13,17,17},folderIcon,ink);
  if(i==1){Path p;p.addStar({float(mark+6),21},4,3.f,8.f);g.setColour(ink);g.fillPath(p);}
  if(i==2){
   g.setColour(ink);g.drawEllipse(mark,14,15,15,1.3f);g.drawEllipse(mark+4,14,7,15,1.2f);rule(g,mark,21,15,1,ink);
  }
  center(g,item.translated(11,0),name,13.3f,ink,true);
  if(tab==i)box(g,{item.getX()+5,40,interval-10,3},violet,1);
  hit(item,name,[this,i]{change(Tab(i));});
 }
 tool(g,{w-36,7,28,28},closeIcon,"Close Library",[this]{if(onClose)onClose();});
}
inline void LibraryPane::drawPins(Graphics& g){
 int w=getWidth(),left=13;box(g,{6,43,w-6,37},panel);rule(g,6,79,w-6,1,edge);
 auto pin=[&](String name,File path,bool custom,bool sounds){
  int length=sounds?80:std::clamp(name.length()*7+33,64,119);
  if(left+length>w-43)return;
  Box r{left,49,length,24};bool active=sounds?current.kind==Place::sounds:current.kind==Place::directory&&path==current.path;
  if(active||r.contains(pointer))box(g,r,active?violet.withAlpha(.17f):rail,5);
  icon(g,{left+5,53,16,16},sounds?waveIcon:folderIcon,active?violet:custom?mint:sun);
  label(g,{left+25,49,length-27,24},name,12,active?violet:white,active);
  hit(r,sounds?"Sound library":path.getFullPathName(),[=,this]{
   if(sounds){go({});return;}
   if(custom&&context){PopupMenu menu;menu.addItem(1,"Unpin folder");if(menu.show()==1)preferences.togglePin(path);return;}
   if(!custom&&name=="Clips")path.createDirectory();
   go({Place::directory,path});
  });left+=length+4;
 };
 pin("Sounds",{},false,true);
 for(auto& path:preferences.pins){
  auto name=path.getFileName();pin(name.isEmpty()?path.getFullPathName():name,path,true,false);
 }
 if(preferences.root!=File{})pin("Clips",preferences.root.getChildFile("Library"),false,false);
 pin("Downloads",downloads,false,false);
 tool(g,{w-37,47,28,27},menuIcon,"Locations and pinned folders",[this]{showLocations();});
}
inline void LibraryPane::drawRows(Graphics& g){
 auto area=listArea();scroll=std::clamp(scroll,0,maxScroll());
 if(visible.empty()){
  center(g,area.reduced(9,0),waiting?"Opening folder...":folderIssue.isNotEmpty()?folderIssue:
    entries.empty()?"This folder is empty":"No matches",13,quiet);
  return;
 }
 Graphics::ScopedSaveState within(g);g.reduceClipRegion(area);
 for(int k=scroll/rowHeight;k<int(visible.size());++k){
  int y=area.getY()+k*rowHeight-scroll;if(y>=area.getBottom())break;
  int index=visible[k];auto& item=entries[index];Box r{13,y,getWidth()-31,rowHeight-1};
  bool on=index==selection,hover=r.contains(pointer);
  if(hover||on)box(g,r,on?violet.withAlpha(.20f):rail,4);
  RGB tone=item.folder?sun:item.patch>=0?violet:isMidi(item.file)?sun:item.audio()?mint:dim;
  if(on&&engine.audition.active())icon(g,{20,y+7,17,17},playIcon,mint);
  else if(item.folder||item.audio())icon(g,{20,y+6,19,19},item.folder?folderIcon:item.patch>=0||isMidi(item.file)?keyboardIcon:waveIcon,tone);
  else stroke(g,{23,y+8,12,15},quiet,2);
  int detail=item.folder?26:std::clamp(item.detail.length()*7+12,42,r.getWidth()/3);
  label(g,{46,y,r.getWidth()-detail-37,rowHeight},item.name,12.8f,on?violet:white,on);
  label(g,{r.getRight()-detail-5,y,detail,rowHeight},item.folder?String::charToString(0x203a):item.detail,item.folder?17:11.1f,quiet,false,Justification::centredRight);
  auto tip=item.patch>=0?item.name+"   /   "+presets[item.patch].path:item.file.getFullPathName();
  hit(r.getIntersection(area),tip,[this,index]{
   if(index>=int(entries.size()))return;
   auto item=entries[index];
   if(context&&item.folder){preferences.togglePin(item.file);return;}
   if(context&&item.patch<0){stop();item.file.revealToUser();return;}
   choose(index);
  });
 }
 if(maxScroll()>0){
  int travel=area.getHeight(),handle=std::max(23,travel*travel/(int(visible.size())*rowHeight));
  int y=area.getY()+int(double(scroll)*(travel-handle)/maxScroll());
  Box r{getWidth()-15,area.getY(),12,travel};
  box(g,{r.getX()+4,y,4,handle},r.contains(pointer)?white:dim,2);
  hit(r,"Scroll",[=,this]{
   if(pointer.y<y||pointer.y>y+handle)scroll=std::clamp(int(double(pointer.y-r.getY()-handle/2)*maxScroll()/(travel-handle)),0,maxScroll());
   moving=[=,this,at=scroll](int,int dy){scroll=std::clamp(at+int(double(dy)*maxScroll()/(travel-handle)),0,maxScroll());};
  },MouseCursor::DraggingHandCursor);
 }
}
inline void LibraryPane::drawPlayer(Graphics& g){
 int w=getWidth(),y=getHeight()-88;
 box(g,{6,y,w-6,88},deck);rule(g,6,y,w-6,1,edge);
 bool on=engine.audition.active();
 auto audio=selected()?entries[selection]:LibraryItem{};
 auto err=notice.isNotEmpty()?notice:selected()?engine.audition.error():String{};
 auto caption=err.isNotEmpty()?err:selected()?audio.name:"Select a sound to preview";
 tool(g,{12,y+9,28,28},on?stopIcon:playIcon,on?"Stop preview":"Play preview",[this]{
  if(engine.audition.active())stop();else if(selected())choose(selection);
 },on?mint:selected()?white:dim);
 label(g,{45,y+7,w-146,29},caption,12,err.isNotEmpty()?red:on?mint:quiet,false);
 auto r=levelBox();int at=r.getX()+int(preferences.volume*(r.getWidth()-1));
 rule(g,r.getX(),r.getCentreY(),r.getWidth(),3,edge);rule(g,r.getX(),r.getCentreY(),at-r.getX(),3,mint);
 dot(g,at,r.getCentreY()+1,4,white);
 hit(r,"Preview volume",[=,this]{
  moving=[=,this](int,int){preferences.volume=std::clamp(float(pointer.x-r.getX())/(r.getWidth()-1),0.f,1.f);engine.audition.level=preferences.volume;};
  moving(0,0);onRelease=[this]{preferences.save();};
 },MouseCursor::LeftRightResizeCursor);
 rule(g,14,y+41,w-28,2,edge);if(on)rule(g,14,y+41,int((w-28)*engine.audition.progress()),2,mint);
 Box left{14,y+51,(w-34)/2,28},right=left.translated(left.getWidth()+6,0);
 if(audio.patch>=0){
  button(g,left,"Add track",[this]{use(false);},true);
  button(g,right,"Replace sound",[this]{use(true);});
 }else if(selected()){
  button(g,left,isMidi(audio.file)||isSample(audio.file)?"Import":audio.file.hasFileExtension("vtxsong")?"Open song":"Show in Explorer",[this]{use(false);},true);
  if(isSample(audio.file))button(g,right,"Sampler",[this]{use(true);});
  else button(g,right,"Open folder",[this]{chooseFolder();});
 }else{
  button(g,left,"Import audio or MIDI",[this]{stop();if(onImport)onImport({},false);});
  button(g,right,"Sampler from file",[this]{stop();if(onImport)onImport({},true);});
 }
}
inline void LibraryPane::drawFiles(Graphics& g){
 drawPins(g);int w=getWidth();
 auto arrow=[&](int x,int code,String name,bool enabled,Fn f){
  Box b{x,85,27,30};if(b.contains(pointer))box(g,b,rail,4);
  center(g,b,String::charToString(code),17,enabled?white:dim);
  if(enabled)hit(b,name,std::move(f));
 };
 arrow(13,0x2190,"Back",!past.empty(),[this]{backOrForward(true);});
 arrow(42,0x2192,"Forward",!future.empty(),[this]{backOrForward(false);});
 arrow(71,0x2191,"Up / This PC",true,[this]{up();});
 tool(g,{w-74,85,29,29},folderIcon,"Open folder",[this]{chooseFolder();},sun);
 if(current.kind==Place::directory){
  bool pinned=preferences.pinned(current.path);
  button(g,{w-42,86,33,28},pinned?"-":"+",
    [this]{preferences.togglePin(current.path);},pinned,pinned?"Unpin folder":"Pin folder");
 }else tool(g,{w-40,85,28,29},loopIcon,"Refresh",[this]{if(current.kind==Place::sounds)presets=soundChoices();go(current,false);});
 auto title=current.kind==Place::sounds?(family.isEmpty()?String("All families"):family):StringArray{"All files","Audio","MIDI","Instruments"}[kind];
 button(g,{w-127,122,114,29},title+"  "+String::charToString(0x25be),[this]{showFilter();});
 label(g,{16,154,w-111,27},current.kind==Place::sounds?"Sound library":current.kind==Place::computer?"Drives":"Name",12,quiet,true);
 label(g,{w-108,154,92,27},waiting?String{}:String(int(visible.size()))+(visible.size()==1?" item":" items"),11.5f,dim,false,Justification::centredRight);
 rule(g,14,181,w-28,1,edge);
 drawRows(g);drawPlayer(g);
}
inline void LibraryPane::drawWeb(Graphics& g){
 int w=getWidth();auto info=web.info();
 auto nav=[&](int x,int code,String tip,Fn f,bool enabled=true){
  Box r{x,53,28,30};if(r.contains(pointer))box(g,r,rail,5);
  center(g,r,String::charToString(code),17,enabled?white:dim);
  if(enabled)hit(r,tip,f);
 };
 nav(11,0x2190,"Back",[this]{web.goBack();},info.back);
 nav(43,0x2192,"Forward",[this]{web.goForward();},info.forward);
 if(info.busy)tool(g,{75,54,28,28},closeIcon,"Stop loading",[this]{web.refresh();});
 else nav(75,0x21bb,"Reload",[this]{if(web.info().ready)web.refresh();else visit(shownUrl.isEmpty()?requestedUrl:shownUrl);});
 auto url=shownUrl.isEmpty()?requestedUrl:shownUrl;
 Box star{w-80,53,30,30};bool saved=preferences.bookmarked(url);
 Path shape;shape.addStar(star.getCentre().toFloat(),5,5.1f,10.2f);
 g.setColour(saved?violet:quiet);if(saved)g.fillPath(shape);else g.strokePath(shape,PathStrokeType(1.6f));
 hit(star,saved?"Remove bookmark":"Bookmark this page",[this]{toggleBookmark();});
 tool(g,{w-42,54,30,28},menuIcon,"Bookmarks, zoom and external browser",[this]{showBookmarks();});
 int left=14;
 for(auto b:preferences.marks){
  int span=std::clamp(34+b.name.length()*7,63,129);if(left+span>w-15)break;
  Box r{left,89,span,26};if(r.contains(pointer))box(g,r,rail,5);
  dot(g,left+10,102,7,b.url.contains("splice.com")?violet:mint);
  center(g,{left+2,93,16,18},b.name.substring(0,1).toUpperCase(),10,back,true);
  label(g,{left+22,89,span-23,26},b.name,12,white);
  hit(r,b.url,[this,b]{if(context){PopupMenu m;m.addItem(1,"Remove bookmark");if(m.show()==1)preferences.toggleMark({},b.url);}else visit(b.url);});
  left+=span+4;
 }
 auto problem=notice.isEmpty()?String(info.problem.c_str()):notice;
 auto detail=problem.isNotEmpty()?problem:info.busy?String("Loading..."):String(info.title.c_str());
 label(g,{17,116,w-153,30},detail,11.8f,problem.isNotEmpty()?red:quiet);
 button(g,{w-131,118,118,26},expanded?"Restore":"Expand",[this]{expanded=!expanded;if(onLayout)onLayout();});
 box(g,pageArea(),back);if(!info.ready)center(g,pageArea().reduced(12),problem.isEmpty()?"Opening browser...":problem,14,quiet);
 if(info.busy)rule(g,7,148,w-7,2,violet);
}
inline void LibraryPane::paint(Graphics& g){
 targets.clear();g.fillAll(panel);drawTabs(g);
 if(tab==files)drawFiles(g);
 else if(tab==browser)drawWeb(g);
 else{
  auto body=getLocalBounds().withTrimmedTop(43);int y=body.getCentreY();
  mark(g,{body.getCentreX()-26,y-54,52,52});center(g,{12,y+14,getWidth()-24,36},"Coming soon",20,white,true);
 }
 rule(g,0,0,1,getHeight(),edge);
 if(!(tab==browser&&expanded)){
  box(g,{2,getHeight()/2-25,3,50},pointer.x>=0&&pointer.x<7?violet:dim,1.5f);
  hit({0,0,7,getHeight()},"Resize library",[this]{
   moving=[this,start=getWidth()](int dx,int){
    (tab==browser?webWidth:fileWidth)=std::clamp(start-dx,332,getParentWidth());
    if(onLayout)onLayout();
   };
  },MouseCursor::LeftRightResizeCursor);
 }
}
}
