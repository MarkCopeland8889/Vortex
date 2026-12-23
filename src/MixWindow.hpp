#pragma once
namespace va {
// A second view of the same console. Only geometry and hover state are window-local.
class FloatingConsole final:public Component {
 Studio& app;
 vector<Studio::Hit> controls;
 juce::Point<int> here{-1,-1};
 int scroll=0,view=0;
public:
 explicit FloatingConsole(Studio& s,int type=0):app(s),view(type){setWantsKeyboardFocus(true);setSize(1080,440);}
 void paint(Graphics& g) override{
  g.fillAll(back);if(app.home)return;
  auto mainHits=std::move(app.hits);
  app.hits.clear();
  const ScopedValueSetter<int> w(app.edgeX,getWidth());
  const ScopedValueSetter<juce::Point<int>> cursor(app.mouse,here);
  std::swap(app.mixX,scroll);
  if(view)app.drawGenerator(g,getLocalBounds(),view);else app.drawMixer(g,getLocalBounds());
  controls=std::move(app.hits);
  app.hits=std::move(mainHits);
  std::swap(app.mixX,scroll);
 }
 void mouseMove(const MouseEvent& e)override{
  here=e.getPosition();if(app.riding){app.mouse=here;app.moved=true;app.updateDrag();}
  setMouseCursor(app.riding?MouseCursor::NoCursor:MouseCursor::NormalCursor);repaint();
 }
 void mouseExit(const MouseEvent&)override{here={-1,-1};repaint();}
 void mouseDown(const MouseEvent& e)override{
  if(app.home)return;
  here=e.getPosition();grabKeyboardFocus();
  if(app.riding){app.mouse=here;if(e.mods.isPopupMenu())app.cancelDrag();else app.completeDrag();setMouseCursor(MouseCursor::NormalCursor);return;}
  if(app.drag)app.cancelDrag();
  app.shift=e.mods.isShiftDown();app.control=e.mods.isCommandDown();app.right=e.mods.isPopupMenu();app.twice=e.getNumberOfClicks()>1;app.downAt=app.mouse=here;app.drag=nullptr;app.moved=false;
  Fn f;for(auto i=controls.rbegin();i!=controls.rend();++i)if(i->area.contains(here)){f=i->fn;break;}
  if(f)app.attempt(f);
  if(app.drag&&app.rideable){app.updateDrag();setMouseCursor(MouseCursor::NoCursor);}
  app.repaint();repaint();
 }
 void mouseDrag(const MouseEvent& e)override{app.mouseDrag(e);here=e.getPosition();}
 void mouseUp(const MouseEvent& e)override{app.mouseUp(e);here=e.getPosition();if(!app.riding){app.mouse={-1,-1};setMouseCursor(MouseCursor::NormalCursor);}}
 void mouseWheelMove(const MouseEvent&,const MouseWheelDetails& w)override{scroll=std::max(0,scroll-roundToInt(w.deltaY*650));repaint();}
 bool keyPressed(const KeyPress& k)override{return app.keyPressed(k);}
 bool keyStateChanged(bool down)override{return app.keyStateChanged(down);}
 void focusLost(FocusChangeType)override{if(app.rideable)app.cancelDrag();setMouseCursor(MouseCursor::NormalCursor);if(!app.nativePanel)app.releaseKeys();}
};
struct MixerWindow final:DocumentWindow {
 explicit MixerWindow(Studio& owner):DocumentWindow("Vortex   /   Mixer",back,closeButton){
  setUsingNativeTitleBar(true);setResizable(true,true);setResizeLimits(420,280,6000,3500);
  setContentOwned(new FloatingConsole(owner),true);centreAroundComponent(&owner,1050,432);
 }
 void closeButtonPressed()override{setVisible(false);}
};
inline void Studio::popMixer(){
 if(!detached)detached=make_unique<MixerWindow>(*this);
 if(detached->isVisible()){detached->setVisible(false);dock=mixer;return;}
 detached->setVisible(true);detached->toFront(true);if(dock==mixer)dock=piano;
}
}
