#pragma once
namespace va {
// The same processor backs the editor, monitored notes and transport. The editor is
// detached on the message thread before either its host or its last owner is released.
struct EditorHost final:Component,private AudioProcessorListener {
 Studio& app;
 Native& native;
 Viewport port;
 unique_ptr<AudioProcessorEditor> editor;
 TextButton typing{"Play keys"},down{"-"},up{"+"},silence{"Panic"},play{"Play"},record{"Rec"};
 static constexpr int foot=92;
 int mouseKey=-1;
 bool waitForK=false;
 std::array<bool,128> playingKeys{};
 explicit EditorHost(Studio& owner,Native& instance):app(owner),native(instance),editor(native.editor()){
  require(editor!=nullptr,"This plug-in has no native editor");
  setWantsKeyboardFocus(true);
  addAndMakeVisible(port);port.setViewedComponent(editor.get(),false);
  port.setScrollBarsShown(true,true);port.setScrollBarThickness(12);
  for(auto* b:{&typing,&down,&up,&silence,&play,&record}){
   addAndMakeVisible(b);b->setWantsKeyboardFocus(false);
   b->setColour(TextButton::buttonColourId,rail);b->setColour(TextButton::buttonOnColourId,mint);
   b->setColour(TextButton::textColourOnId,back);b->setColour(TextButton::textColourOffId,white);
  }
  typing.onClick=[this]{toggleKeys();};
  down.onClick=[this]{app.changeOctave(app.octave-1);};
  up.onClick=[this]{app.changeOctave(app.octave+1);};
  silence.onClick=[this]{panic();};
  play.onClick=[this]{app.attempt([&]{app.playStop();});};
  record.onClick=[this]{app.attempt([&]{app.record();});};
  setSize(std::max(540,editor->getWidth()+14),editor->getHeight()+foot+14);
  native.plugin->addListener(this);refresh();
 }
 ~EditorHost()override{
  native.plugin->removeListener(this);
  port.setViewedComponent(nullptr,false);editor.reset();
 }
 void audioProcessorParameterChanged(AudioProcessor*,int,float)override{app.nativeDirty.store(true);}
 void audioProcessorChanged(AudioProcessor*,const ChangeDetails&)override{app.nativeDirty.store(true);}
 void resized()override{port.setBounds(getLocalBounds().withTrimmedBottom(foot));int y=getHeight()-foot+5;
  typing.setBounds(9,y,92,25);down.setBounds(108,y,25,25);up.setBounds(183,y,25,25);
  play.setBounds(getWidth()-184,y,54,25);record.setBounds(getWidth()-125,y,50,25);silence.setBounds(getWidth()-70,y,60,25);
 }
 int baseKey()const{return app.tr()&&app.tr()->sound==kit?36:(app.octave+1)*12;}
 void refresh(){
  typing.setToggleState(app.typing,dontSendNotification);typing.setButtonText(app.typing?"Keys on":"Play keys");
  play.setButtonText(app.engine.running?"Stop":"Play");record.setToggleState(app.recordRequest,dontSendNotification);
  repaint(0,getHeight()-foot,getWidth(),foot);
 }
 void toggleKeys(){
  app.releaseKeys();app.typing=!app.typing;playingKeys.fill(false);
  if(isShowing())grabKeyboardFocus();refresh();
 }
 void releaseInput(){app.releaseKeys();playingKeys.fill(false);mouseKey=-1;}
 void panic(){releaseInput();app.engine.send({Action::panic});}
 bool keyPressed(const KeyPress& k)override{
  if(k.getModifiers().isCommandDown()||k.getModifiers().isAltDown())return false;
  auto code=k.getKeyCode();
  if(code==KeyPress::escapeKey){app.typing=false;panic();return true;}
  if(code=='K'&&!app.typing){waitForK=true;toggleKeys();return true;}
  if(code==KeyPress::spaceKey){app.attempt([&]{app.playStop();});return true;}
  if(app.typing&&typingKeys().indexOfChar((juce_wchar)code)>=0){
   if(code!='K'||!waitForK){
    app.keyPressed(k);
    int key=baseKey()+typingKeys().indexOfChar((juce_wchar)code);
    if(key<128)playingKeys[key]=true;
   }
   return true;
  }
  return false;
 }
 bool keyStateChanged(bool downNow)override{
  if(!downNow&&!KeyPress::isKeyCurrentlyDown('K'))waitForK=false;
  return app.keyStateChanged(downNow);
 }
 // Some VST3 windows consume JUCE key events in their embedded child. Only
 // check the musical mapping while this editor has focus and Play keys is on.
 void pollKeys(){
  if(!app.typing||!isShowing())return;
  bool listen=(getTopLevelComponent()->hasKeyboardFocus(true)||app.nativePanel->isActiveWindow())&&!Component::getCurrentlyModalComponent();
  auto mods=ModifierKeys::getCurrentModifiersRealtime();auto map=typingKeys();
  for(int i=0;i<map.length();++i){
   int pitch=baseKey()+i;if(pitch>127)continue;
   bool pressed=KeyPress::isKeyCurrentlyDown(map[i]);
   if(map[i]=='K'&&waitForK){if(pressed)continue;waitForK=false;}
   if(listen&&pressed&&!playingKeys[pitch]&&!mods.isCommandDown()&&!mods.isAltDown())app.press(pitch);
   if(!pressed&&mouseKey!=pitch&&(playingKeys[pitch]||(listen&&app.held.count(pitch))))app.release(pitch);
   playingKeys[pitch]=pressed&&(listen||playingKeys[pitch]);
  }
 }
 Box piano()const{return {9,getHeight()-foot+35,getWidth()-18,foot-42};}
 template<class F>void eachKey(F process)const{
  auto area=piano();int base=baseKey(),count=std::min(24,128-base),whiteCount=0;
  for(int n=0;n<count;++n)if(!MidiMessage::isMidiNoteBlack(base+n))++whiteCount;
  float w=float(area.getWidth())/std::max(1,whiteCount);
  for(int layer=0;layer<2;++layer){
   int i=0;
   for(int n=0;n<count;++n){
    bool dark=MidiMessage::isMidiNoteBlack(base+n);int x=area.getX()+roundToInt(w*i);
    if(!dark)++i;if(dark!=bool(layer))continue;
    Box key=dark?Box{x-roundToInt(w*.3f),area.getY(),roundToInt(w*.6f),area.getHeight()*3/5}
                :Box{x,area.getY(),area.getX()+roundToInt(w*i)-x-1,area.getHeight()};
    process(base+n,key,dark);
   }
  }
 }
 void paint(Graphics& g)override{
  g.fillAll(back);int y=getHeight()-foot;
  box(g,{0,y,getWidth(),foot},panel);center(g,{134,y+5,48,25},noteName(baseKey()),13,white,true);
  auto* t=app.tr();label(g,{221,y+5,getWidth()-413,25},t&&t->midi()?t->name:"Select an instrument",13,t&&t->midi()?mint:quiet,true);
  auto map=typingKeys();
  eachKey([&](int key,Box rect,bool dark){
   box(g,rect,app.engine.keyLit(key)?mint:dark?back:RGB(0xffdce0ec),3);
   int index=key-baseKey();
   if(app.typing&&index<map.length())center(g,rect.withTrimmedTop(rect.getHeight()-18),String::charToString(map[index]),12,dark&&!app.engine.keyLit(key)?white:back,true);
  });
 }
 void mouseDown(const MouseEvent& e)override{if(isShowing())grabKeyboardFocus();mouseDrag(e);}
 void mouseDrag(const MouseEvent& e)override{
  int next=-1;eachKey([&](int key,Box r,bool){if(r.contains(e.getPosition()))next=key;});
  if(next==mouseKey)return;
  if(mouseKey>=0)app.release(mouseKey);
  mouseKey=next;if(next>=0)app.press(next);
 }
 void mouseUp(const MouseEvent&)override{if(mouseKey>=0)app.release(mouseKey);mouseKey=-1;}
};
struct PluginFrame final:DocumentWindow{
 Studio& app;
 PluginFrame(Studio& owner,Native& n):DocumentWindow(n.title()+"   /   Vortex",panel,allButtons,!owner.verify),app(owner){
  auto content=make_unique<EditorHost>(owner,n);
  setUsingNativeTitleBar(true);setResizable(true,true);setResizeLimits(490,255,6500,4400);
  auto area=Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea.reduced(32);
  int width=std::min(area.getWidth(),content->getWidth()),height=std::min(area.getHeight(),content->getHeight()+34);
  setContentOwned(content.release(),false);
  centreWithSize(width,height);
 }
 EditorHost& host(){return *static_cast<EditorHost*>(getContentComponent());}
 void closeButtonPressed()override{app.closingPanel=true;}
};
inline void Studio::syncNative(bool force){
 if(!nativePanel||(!force&&!nativeDirty.load()&&!nativeDebounce))return;
 nativeDirty=false;nativeDebounce=0;
 auto& link=nativeLink;
 auto* field=link.storedState(song);if(!field)return;
 auto next=link.processor->state();
 if(next==link.baseline)return;
 doc.edit("Edited "+link.processor->title(),[&](Song& copy){
  *link.storedState(copy)=next;
  if(link.slot)for(auto& f:link.track?copy.track(link.track)->inserts:copy.inserts)if(f.id==link.slot&&!f.settings.empty()){
   for(int i=0;i<link.processor->count();++i){
    auto it=f.settings.find(link.processor->parameterKey(i));if(it!=f.settings.end())it->second=link.processor->read(i);
   }
  }
 });
 link.baseline=link.stored=next;autosaveCountdown=35;
 if(link.slot){
  auto& active=link.track?engine.newest->strip(link.track)->fx:engine.newest->master;
  for(size_t k=0;k<active.fx.size();++k)if(active.fx[k]==link.processor){
   for(auto& f:link.track?song.track(link.track)->inserts:song.inserts)if(f.id==link.slot)active.loaded[k]=f;
   for(int i=0;i<(int)active.controls[k].size()&&i<link.processor->count();++i)active.controls[k][i].second=link.processor->read(i);
  }
 }else if(auto* strip=engine.newest->strip(link.track))strip->loadedVoice=next;
 repaint();
}
inline void Studio::closeNative(bool capture){
 if(!nativePanel)return;
 if(capture)syncNative(true);
 releaseKeys();
 nativePanel.reset();nativeLink={};nativeDirty=false;nativeDebounce=0;closingPanel=false;
}
inline void Studio::serviceNative(){
 if(closingPanel){closingPanel=false;closeNative();return;}
 auto& host=static_cast<PluginFrame*>(nativePanel.get())->host();
 bool front=verify||Process::isForegroundProcess();
 if(!front&&wasFront)host.releaseInput();
 wasFront=front;
 if(front)host.pollKeys();host.refresh();
 if(nativeDirty.exchange(false))nativeDebounce=12;
 if(!rideable&&nativeDebounce>0&&!--nativeDebounce&&!recordRequest)syncNative(true);
}
inline void Studio::pluginWindow(){
 if(safeMode){enablePlugins();return;}
 bool instr=dock==instrument;int track=masterSelected&&!instr?0:selected;
 require((track&&tr())||(!instr&&masterSelected),"Choose a track");
 auto& chain=track?tr()->inserts:song.inserts;
 require(instr||(fxIndex>=0&&fxIndex<(int)chain.size()&&!chain[fxIndex].bypass),"Choose an active insert");
 int slot=instr?0:chain[fxIndex].id;
 if(unavailable(slot?slot:track)){repairMenu();return;}
 if(nativePanel&&nativeLink.track==track&&nativeLink.slot==slot){if(!verify)nativePanel->toFront(true);return;}
 closeNative();auto processor=engine.newest->processorAt(track,slot);
 auto* p=dynamic_cast<Native*>(processor.get());require(p,"Choose a native VST3 plug-in");
 nativeLink={track,slot,instr?tr()->instrument:chain[fxIndex].name,instr?tr()->voiceState:chain[fxIndex].state,p->state(),processor};
 try{
  nativePanel=make_unique<PluginFrame>(*this,*p);
  if(!verify){nativePanel->setVisible(true);nativePanel->toFront(true);}
 }catch(...){nativeLink={};throw;}
 say("Live editor   /   Play keys or use a MIDI input");
}
}
