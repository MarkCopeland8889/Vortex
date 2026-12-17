#pragma once
#include "LibraryModel.hpp"
namespace va {
struct LibraryPane final:Component,TooltipClient {
 enum Tab{files,ai,browser};
 Tab tab=files;
 Transport& engine;
 const File downloads=[](){
  auto path=downloadsDirectory();
  return path.empty()?File::getSpecialLocation(File::userHomeDirectory).getChildFile("Downloads"):File(String(path.c_str()));
 }();
 LibraryPrefs preferences;
 DirectorySource directory;
 Browser web;
 String homeUrl="https://splice.com/",shownUrl,requestedUrl,notice,folderIssue;
 double zoom=1;
 bool expanded=false,waiting=false,initialized=false;
 int fileWidth=390,webWidth=720;
 int widthFor(int parent)const{
  if(tab==browser&&expanded)return parent;
  auto target=tab==browser?webWidth:fileWidth;
  return std::clamp(target,332,std::max(332,parent-(tab==browser?350:680)));
 }
 Fn onClose,onLayout,onFocus;
 std::function<void(File,bool)> onImport;
 std::function<void(SoundChoice,bool)> onPatch;
 std::function<void(File)> onSong;
 TextEditor location,filter,address;
 Place current;
 vector<Place> past,future;
 vector<LibraryItem> entries;
 vector<SoundChoice> presets;
 vector<int> visible;
 int selection=-1,scroll=0,kind=0;
 String family;
 static constexpr int rowHeight=32;
 struct Hit{Box area;String tip;Fn fn;MouseCursor::StandardCursorType cursor;};
 vector<Hit> targets;
 juce::Point<int> pointer{-1,-1};
 bool context=false;
 Fn onRelease;
 std::function<void(int,int)> moving;
 explicit LibraryPane(Transport& t,File settings):engine(t),preferences(settings){
  setOpaque(true);setWantsKeyboardFocus(true);
  for(auto* field:{&location,&filter,&address}){
   addChildComponent(field);
   field->setSelectAllWhenFocused(true);field->setFont(FontOptions("Segoe UI",14.f,Font::plain));
   field->setColour(TextEditor::backgroundColourId,back);
   field->setColour(TextEditor::textColourId,white);
   field->setColour(TextEditor::highlightColourId,violet.withAlpha(.42f));
   field->setColour(TextEditor::outlineColourId,Colours::transparentBlack);
   field->setColour(TextEditor::focusedOutlineColourId,violet);
   field->setBorder({3,6,3,5});field->setPopupMenuEnabled(true);
   field->onEscapeKey=[this]{stop();if(isShowing())grabKeyboardFocus();syncFields();};
  }
  location.setTextToShowWhenEmpty("Folder path",dim);
  filter.setTextToShowWhenEmpty("Search this folder",dim);
  address.setTextToShowWhenEmpty("Search or enter address",dim);
  location.onReturnKey=[this]{invoke([&]{openAddress(location.getText());});};
  location.onFocusLost=[this]{location.setText(current.title(),false);};
  filter.onTextChange=[this]{refilter();};
  filter.onReturnKey=[this]{invoke([&]{if(!visible.empty())choose(visible.front());});};
  address.onReturnKey=[this]{invoke([&]{visit(address.getText());});};
  engine.audition.level=preferences.volume;
 }
 ~LibraryPane()override{
  web.close();stop();
  for(auto* f:{&location,&filter,&address}){f->onFocusLost=nullptr;f->onTextChange=nullptr;}
 }
 void invoke(Fn f){
  notice.clear();
  try{f();}catch(const std::exception& e){notice=String::fromUTF8(e.what());}
  repaint();
 }
 bool textFocus()const{return filter.hasKeyboardFocus(true)||location.hasKeyboardFocus(true)||address.hasKeyboardFocus(true);}
 void stop(){engine.audition.stop();}
 void syncFields(){
  location.setText(current.title(),false);location.setCaretPosition(location.getTotalNumChars());
  address.setText(shownUrl.isEmpty()?requestedUrl:shownUrl,false);address.setCaretPosition(0);
 }
 void open(){
  if(!initialized){initialized=true;invoke([&]{go({},false);});}
  else if(current.kind==Place::sounds){selection=-1;scroll=0;family.clear();filter.setText({},false);refilter();}
  if(tab!=files)change(files);
  if(current.kind!=Place::sounds)go({});
  setVisible(true);
  layout();
 }
 void hide(){
  stop();setVisible(false);syncWeb();
 }
 void change(Tab next){
  stop();tab=next;notice.clear();
  if(onFocus)onFocus();
  if(onLayout)onLayout();
  layout();
  if(next==browser&&requestedUrl.isEmpty())visit(homeUrl);
  if(isShowing())grabKeyboardFocus();
  repaint();
 }
 void tick(){
  if(waiting&&directory.poll(entries,folderIssue)){waiting=false;refilter();}
  if(tab==browser&&web.state){
   auto info=web.info();String url(info.uri.c_str());
   if(url.isNotEmpty()&&url!=shownUrl){
    shownUrl=url;
    if(!address.hasKeyboardFocus(true)){address.setText(url,false);address.setCaretPosition(0);}
   }
  }
 }
 Box pageArea()const{return {6,151,getWidth()-6,std::max(0,getHeight()-151)};}
 Box listArea()const{return {8,183,getWidth()-15,std::max(0,getHeight()-276)};}
 Box levelBox()const{return {getWidth()-92,getHeight()-71,77,20};}
 void syncWeb(){
  if(!web.state)return;
  auto r=getTopLevelComponent()->getLocalArea(this,pageArea());
  web.place(r.getX(),r.getY(),r.getWidth(),r.getHeight(),isShowing()&&tab==browser);
 }
 void layout(){
  int w=getWidth();
  location.setVisible(tab==files);filter.setVisible(tab==files);address.setVisible(tab==browser);
  location.setBounds(103,86,std::max(10,w-181),28);
  filter.setBounds(14,122,std::max(10,w-148),29);
  address.setBounds(109,53,std::max(10,w-193),30);
  syncWeb();
 }
 void resized()override{layout();}
 void moved()override{syncWeb();}
 void visibilityChanged()override{if(!isVisible())stop();syncWeb();}
 void visit(String input){
  auto url=siteFor(input);require(url.isNotEmpty(),"Enter a web address or search.");
  requestedUrl=url;shownUrl.clear();address.setText(url,false);address.setCaretPosition(0);
  if(isShowing())grabKeyboardFocus();
  if(!getPeer()||preferences.root==File{})return;
  if(!web.state||(!web.info().ready&&!web.info().busy)){
   auto profile=preferences.root.getChildFile("WebProfile");
   require(profile.createDirectory().wasOk(),"Cannot create the browser profile");
   web.start(getPeer()->getNativeHandle(),profile.getFullPathName().toWideCharPointer(),url.toWideCharPointer());
   web.zoom(zoom);syncWeb();
  }else web.navigate(url.toWideCharPointer());
 }
 void toggleBookmark(){
  auto info=web.info();auto url=String(info.uri.c_str());
  if(url.isEmpty())url=requestedUrl;
  preferences.toggleMark(String(info.title.c_str()),url);
 }
 void openAddress(String text){
  text=text.trim().unquoted();
  if(text.equalsIgnoreCase("Sound library"))go({});
  else if(text.equalsIgnoreCase("This PC"))go({Place::computer});
  else{
   if(text.length()==2&&text[1]==':')text+="\\";
   require(File::isAbsolutePath(text),"Enter an absolute path or choose a folder");
   go({Place::directory,File(text)});
  }
  if(isShowing())grabKeyboardFocus();
 }
 void go(Place next,bool history=true){
  stop();notice.clear();directory.cancel();waiting=false;
  if(history&&current!=next){past.push_back(current);if(past.size()>128)past.erase(past.begin());future.clear();}
  current=next;entries.clear();visible.clear();selection=-1;scroll=0;family.clear();kind=0;folderIssue.clear();
  filter.setText({},false);filter.setTextToShowWhenEmpty(current.kind==Place::sounds?"Find a sound":"Search this folder",dim);
  syncFields();
  if(current.kind==Place::sounds){
   if(presets.empty())presets=presetIndex();
   for(int i=0;i<int(presets.size());++i){
    auto& p=presets[i];entries.push_back({p.name,p.family,{},false,i});
   }
   refilter();
  }else{
   waiting=true;directory.request(current);
  }
  repaint();
 }
 void backOrForward(bool back){
  auto& from=back?past:future;auto& to=back?future:past;if(from.empty())return;
  to.push_back(current);auto target=from.back();from.pop_back();go(target,false);
 }
 void up(){
  if(current.kind==Place::sounds){go({Place::computer});return;}
  if(current.kind==Place::computer){go({});return;}
  auto parent=current.path.getParentDirectory();
  go(parent==current.path?Place{Place::computer}:Place{Place::directory,parent});
 }
 void refilter(){
  visible.clear();scroll=0;
  auto query=filter.getText().trim();
  for(int i=0;i<int(entries.size());++i){
   auto& item=entries[i];
   if(family.isNotEmpty()&&item.detail!=family)continue;
   if(!item.folder&&kind&&!(kind==1?isSample(item.file):kind==2?isMidi(item.file):isBank(item.file)))continue;
   if(query.isNotEmpty()&&!item.name.containsIgnoreCase(query)&&!item.detail.containsIgnoreCase(query)&&
      !(item.patch>=0&&presets[item.patch].path.containsIgnoreCase(query)))continue;
   visible.push_back(i);
  }
  if(selection>=0&&std::find(visible.begin(),visible.end(),selection)==visible.end()){stop();selection=-1;}
  repaint();
 }
 int maxScroll()const{return std::max(0,int(visible.size())*rowHeight-listArea().getHeight());}
 bool selected()const{return selection>=0&&selection<int(entries.size());}
 void choose(int index){
  if(index<0||index>=int(entries.size()))return;
  auto item=entries[index];stop();notice.clear();
  if(item.folder){go({Place::directory,item.file});return;}
  selection=index;
  auto rate=engine.hz.load();
  if(item.patch>=0)engine.audition.play(presets[item.patch],rate);
  else if(item.audio())engine.audition.play(item.file,rate);
  else if(!item.file.hasFileExtension("vtxsong"))notice="No preview for this file type";
  repaint();
 }
 void use(bool secondary){
  if(!selected())return;
  auto item=entries[selection];stop();
  if(item.folder){go({Place::directory,item.file});return;}
  if(item.patch>=0){if(onPatch)onPatch(presets[item.patch],!secondary);}
  else if(isSample(item.file)||isMidi(item.file)){if(onImport)onImport(item.file,secondary);}
  else if(item.file.hasFileExtension("vtxsong")){if(onSong)onSong(item.file);}
  else if(item.file.existsAsFile())item.file.revealToUser();
 }
 void chooseFolder(){
  stop();FileChooser pick("Open a folder in Vortex",current.kind==Place::directory?current.path:File::getSpecialLocation(File::userMusicDirectory));
  if(pick.browseForDirectory())go({Place::directory,pick.getResult()});
 }
 void showLocations();
 void showBookmarks();
 void showFilter();
 void drawTabs(Graphics&);
 void drawPins(Graphics&);
 void drawRows(Graphics&);
 void drawFiles(Graphics&);
 void drawPlayer(Graphics&);
 void drawWeb(Graphics&);
 void paint(Graphics&)override;
 void hit(Box r,String title,Fn f,MouseCursor::StandardCursorType cursor=MouseCursor::PointingHandCursor){targets.push_back({r,title,std::move(f),cursor});}
 void button(Graphics& g,Box r,String title,Fn f,bool active=false,String tip={}){
  box(g,r,active?violet:r.contains(pointer)?edge:rail,5);
  center(g,r.reduced(3,0),title,12.3f,active?back:white,true);
  hit(r,tip.isEmpty()?title:tip,std::move(f));
 }
 void tool(Graphics& g,Box r,Icon i,String tip,Fn f,RGB ink=quiet){
  if(r.contains(pointer))box(g,r,edge,5);icon(g,r.reduced(5),i,ink);hit(r,tip,std::move(f));
 }
 const Hit* underPointer()const{
  for(auto it=targets.rbegin();it!=targets.rend();++it)if(it->area.contains(pointer))return &*it;
  return nullptr;
 }
 String getTooltip()override{auto* h=underPointer();return h?h->tip:String{};}
 void mouseMove(const MouseEvent& e)override{
  pointer=e.getPosition();auto* h=underPointer();setMouseCursor(h?h->cursor:MouseCursor::NormalCursor);repaint();
 }
 void mouseExit(const MouseEvent&)override{if(!moving){pointer={-1,-1};setMouseCursor(MouseCursor::NormalCursor);repaint();}}
 void mouseDown(const MouseEvent& e)override{
  if(isShowing())grabKeyboardFocus();if(onFocus)onFocus();
  pointer=e.getPosition();context=e.mods.isPopupMenu();moving={};onRelease={};
  auto* h=underPointer();Fn fn=h?h->fn:Fn{};
  if(fn)invoke(fn);else{stop();repaint();}
 }
 void mouseDrag(const MouseEvent& e)override{
  pointer=e.getPosition();if(moving)moving(e.getDistanceFromDragStartX(),e.getDistanceFromDragStartY());repaint();
 }
 void mouseUp(const MouseEvent&)override{
  moving={};auto finish=std::move(onRelease);onRelease={};if(finish)invoke(finish);repaint();
 }
 void mouseWheelMove(const MouseEvent& e,const MouseWheelDetails& d)override{
  if(tab==files&&listArea().contains(e.getPosition())){scroll=std::clamp(scroll-roundToInt(d.deltaY*300),0,maxScroll());repaint();}
 }
 bool keyPressed(const KeyPress& k)override{
  auto code=k.getKeyCode();bool cmd=k.getModifiers().isCommandDown();
  if(cmd&&code=='L'&&tab!=ai){auto& field=tab==browser?address:location;field.grabKeyboardFocus();field.selectAll();return true;}
  if(textFocus())return true;
  if(cmd&&code=='D'&&tab==browser){invoke([&]{toggleBookmark();});return true;}
  if(code==KeyPress::escapeKey){stop();if(onFocus)onFocus();if(isShowing())getParentComponent()->grabKeyboardFocus();return true;}
  if(tab!=files)return false;
  if(code==KeyPress::backspaceKey){invoke([&]{backOrForward(true);});return true;}
  if(code==KeyPress::returnKey){invoke([&]{use(false);});return true;}
  if((code==KeyPress::upKey||code==KeyPress::downKey)&&!visible.empty()){
   int i=int(std::find(visible.begin(),visible.end(),selection)-visible.begin());
   i=i==int(visible.size())?0:std::clamp(i+(code==KeyPress::upKey?-1:1),0,int(visible.size())-1);
   scroll=std::clamp(scroll,std::max(0,(i+1)*rowHeight-listArea().getHeight()),i*rowHeight);
   if(entries[visible[i]].folder){selection=visible[i];stop();}else invoke([&]{choose(visible[i]);});
   repaint();return true;
  }
  return false;
 }
};
}
#include "LibraryView.hpp"
