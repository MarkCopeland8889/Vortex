#pragma once
#include "Ink.hpp"
namespace va {
struct SpectrumWindow final:Component,Timer {
 using XY=juce::Point<int>;
 struct Action { Box b;Fn click;std::function<void(float)> move; };
 vector<Action> actions;Action selected{};
 std::shared_ptr<SpectrumProcessor> fx;
 CurveFX config,initial;
 Fn transport;
 String source;
 bool visual=true,pencil=false,compare=false,dragPoint=false;
 int point=-1,zone=-1,strokeStart=-1,strokeEnd=-1,edgeGrab=0;
 float scale=1;
 std::array<float,SpectrumProcessor::bins> spectrum{};
 std::deque<CurveFX> past,future;
 static constexpr int width=990,height=594;
 const Box graph{58,88,905,287};
 SpectrumWindow(std::shared_ptr<SpectrumProcessor> processor,const CurveFX& state,String key,Fn play,bool test=false)
 :fx(std::move(processor)),config(state),initial(state),transport(std::move(play)),source(std::move(key)){
  point=config.count?0:-1;fx->metering=true;spectrum.fill(-96);
  setSize(width,height);setWantsKeyboardFocus(true);if(!test)startTimerHz(30);
 }
 ~SpectrumWindow()override{stopTimer();fx->metering=false;}
 void timerCallback()override{
  if(visual)for(int i=0;i<spectrum.size();++i){
   float raw=fx->meter[i].load(std::memory_order_relaxed);
   spectrum[i]=std::max(-96.f,std::max(raw,spectrum[i]-2.f));
  }
  repaint();
 }
 void remember(){if(past.size()==80)past.pop_front();past.push_back(config);future.clear();}
 void publish(){
  compare=false;point=std::min(point,config.count-1);zone=std::min(zone,config.sections-1);
  fx->publish(config);repaint();
 }
 void change(Fn fn){remember();fn();publish();}
 void history(bool redo){
  auto& a=redo?future:past;auto& b=redo?past:future;
  if(!a.empty()){b.push_back(config);config=a.back();a.pop_back();publish();}
 }
 void erase(){
  if(fx->dynamics&&zone>=0)change([&]{for(int i=zone+1;i<config.sections;++i)config.zones[i-1]=config.zones[i];--config.sections;});
  if(!fx->dynamics&&point>=0)change([&]{for(int i=point+1;i<config.count;++i)config.bands[i-1]=config.bands[i];--config.count;});
 }
 void close(int answer){if(auto* d=findParentComponentOfClass<DialogWindow>())d->exitModalState(answer);}
 bool keyPressed(const KeyPress& k)override{
  int code=k.getKeyCode();
  if(code==KeyPress::spaceKey)transport();
  else if(code==KeyPress::escapeKey)close(0);
  else if(code==KeyPress::returnKey)close(1);
  else if(code==KeyPress::backspaceKey||code==KeyPress::deleteKey)erase();
  else if(k.getModifiers().isCommandDown()&&code=='Z')history(k.getModifiers().isShiftDown());
  else return false;
  return true;
 }
 int xpos(float f)const{return graph.getX()+roundToInt(CurveFX::axis(f)*graph.getWidth());}
 float curveY(float db)const{return graph.getCentreY()-std::clamp(db,-24.f,24.f)*graph.getHeight()/48.f;}
 int ypos(float db)const{return roundToInt(curveY(db));}
 float freq(int x)const{return std::clamp(CurveFX::hzAt(std::clamp(float(x-graph.getX())/graph.getWidth(),0.f,1.f)),20.f,20000.f);}
 float gain(int y)const{return std::clamp(float(graph.getCentreY()-y)*48.f/graph.getHeight(),-24.f,24.f);}
 static String hz(float f){return f>=1000?number(f*.001,2)+" kHz":number(f,0)+" Hz";}
 void btn(Graphics& g,Box b,String title,Fn click,bool on=false,RGB c=violet){
  box(g,b,on?c:rail,5);label(g,b.reduced(4,0),title,14,on?back:white,true,Justification::centred);
  actions.push_back({b,std::move(click),{}});
 }
 void knob(Graphics& g,Box r,String name,float& field,float lo,float hi,String unit={},bool log=false){
  auto v=log?std::log(field/lo)/std::log(hi/lo):(field-lo)/(hi-lo);
  box(g,r,rail,5);
  label(g,r.reduced(9,0).withHeight(23),name,13,quiet);
  label(g,r.reduced(9,0).withTrimmedTop(15),number(field,hi>200?0:hi>20?1:2)+unit,16,white,true);
  box(g,{r.getX()+3,r.getBottom()-3,roundToInt((r.getWidth()-6)*std::clamp(v,0.f,1.f)),3},mint,1);
  actions.push_back({r,[this]{remember();},[this,&field,lo,hi,log](float x){
   field=std::clamp(log?lo*std::pow(hi/lo,x):std::lerp(lo,hi,x),lo,hi);publish();
  }});
 }
 void header(Graphics& g){
  mark(g,{21,15,32,32});label(g,{62,13,244,36},fx->title(),23,white,true);
  btn(g,{300,16,109,30},"Play / Stop",transport);
  btn(g,{416,16,112,30},"Visualizer",[this]{fx->metering=visual=!visual;},visual,mint);
  btn(g,{535,16,91,30},"Original",[this]{compare=!compare;fx->publish(compare?initial:config);},compare,sun);
  btn(g,{633,16,68,30},"Undo",[this]{history(false);});
  btn(g,{708,16,68,30},"Redo",[this]{history(true);});
  btn(g,{800,16,77,30},"Cancel",[this]{close(0);});
  btn(g,{884,16,79,30},"Apply",[this]{close(1);},true,violet);
  if(fx->dynamics){
   label(g,{24,53,461,26},"Key    "+source,15,mint,true);
   label(g,{480,53,483,26},"Gain reduction    "+number(fx->fullReduction.load())+" dB      Spectral    "+number(fx->maxReduction.load())+" dB",14,sun,false,Justification::centredRight);
  }else{
   label(g,{24,53,653,26},"Click to add    /    Drag to move    /    Wheel for width    /    Right-click to bypass",14,quiet);
   label(g,{770,53,193,26},String(config.count)+" of 20 points",14,mint,true,Justification::centredRight);
  }
 }
 void drawGraph(Graphics& g){
  box(g,graph,RGB(0xff101218),5);
  for(int f:{20,30,40,50,60,70,80,90,100,150,200,300,400,500,600,700,800,900,1000,1500,2000,3000,4000,5000,6000,7000,8000,9000,10000,15000,20000}){
   int x=xpos(float(f));bool major=f==20||f==50||f==100||f==200||f==500||f==1000||f==2000||f==5000||f==10000||f==20000;
   rule(g,x,graph.getY(),1,graph.getHeight(),major?edge:deck);
   if(major)label(g,{x-22,378,44,22},f>=1000?String(f/1000)+"k":String(f),13,quiet,false,Justification::centred);
  }
  for(int db=-24;db<=24;db+=6){
   rule(g,graph.getX(),ypos(float(db)),graph.getWidth(),1,db?deck:quiet);
   label(g,{9,ypos(float(db))-10,40,20},(db>0?String("+"):String{})+String(db),13,db?quiet:white,false,Justification::centredRight);
  }
  Graphics::ScopedSaveState clip(g);g.reduceClipRegion(graph);
  if(fx->dynamics){
   for(int i=0;i<config.sections;++i){
    auto& z=config.zones[i];int x=xpos(z.low),r=xpos(z.high);auto col=!z.enabled?dim:i==zone?mint:violet;
    box(g,{x,88,r-x,287},col.withAlpha(i==zone?.16f:.07f));
    rule(g,x,88,2,287,col);rule(g,r,88,2,287,col);
    if(r-x>=22)label(g,{x+6,91,r-x-8,23},String(i+1)+(z.enabled?"":"   Off"),14,col,true);
   }
   if(strokeStart>=0)box(g,{std::min(strokeStart,strokeEnd),88,std::abs(strokeEnd-strokeStart),287},sun.withAlpha(.22f));
  }
  if(visual){
   Path fill;fill.startNewSubPath(float(graph.getX()),float(graph.getBottom()));
   for(int k=1;k<spectrum.size();++k){
    float frequency=fx->sr*k/float(SpectrumProcessor::size);
    if(frequency>20500)break;
    int x=xpos(frequency);float y=graph.getBottom()-graph.getHeight()*std::clamp((spectrum[k]+90)/90,0.f,1.f);
    fill.lineTo(float(x),y);
   }
   fill.lineTo(float(graph.getRight()),float(graph.getBottom()));fill.closeSubPath();
   g.setGradientFill(ColourGradient(violet.withAlpha(.7f),0,96,violet.withAlpha(.06f),0,378,false));g.fillPath(fill);
   g.setColour(violet.withAlpha(.6f));g.strokePath(fill,PathStrokeType(1.3f));
  }
  Path curve,activity;
  for(int i=0;i<=graph.getWidth();++i){
   int x=graph.getX()+i;float f=freq(x);
   float db=fx->dynamics?config.staticGain(f):config.gain(f);
   int k=std::clamp(roundToInt(f*SpectrumProcessor::size/fx->sr),0,SpectrumProcessor::bins-1);
   float y=curveY(db),z=curveY(db-fx->reduction[k].load(std::memory_order_relaxed));
   if(!i){curve.startNewSubPath(float(x),y);activity.startNewSubPath(float(x),z);}
   else{curve.lineTo(float(x),y);activity.lineTo(float(x),z);}
  }
  g.setColour(mint);g.strokePath(curve,PathStrokeType(2.3f));
  if(visual&&fx->dynamics&&config.spectral){g.setColour(sun);g.strokePath(activity,PathStrokeType(1.8f));}
  if(!fx->dynamics)for(int i=0;i<config.count;++i){
   auto& p=config.bands[i];int x=xpos(p.hz),y=ypos(p.db);RGB col=p.bypass?dim:i==point?sun:mint;
   if(i==point)dot(g,x,y,17,col.withAlpha(.2f));dot(g,x,y,10,col);
   label(g,{x-10,y-10,20,20},String(i+1),11,back,true,Justification::centred);
  }
 }
 void controls(Graphics& g){
  box(g,{20,407,949,172},panel,8);
  if(!fx->dynamics){
   knob(g,{799,422,150,53},"Output",config.trim,-24,12," dB");
   if(point<0){
    label(g,{45,432,718,42},"Click the graph to add your first point.",20,white,true);
    label(g,{45,476,880,39},"Choose a bell, a shelf or a pass filter. Use Join on a left point to draw the segment to its right.",15,quiet);return;
   }
   auto& p=config.bands[point];
   label(g,{39,425,81,38},"Point "+String(point+1),16,mint,true);
   knob(g,{125,422,150,53},"Frequency",p.hz,20,20000," Hz",true);
   knob(g,{284,422,134,53},"Gain",p.db,-24,24," dB");
   knob(g,{427,422,126,53},"Width Q",p.q,.15f,18,"",true);
   btn(g,{563,422,122,53},StringArray{"Bell","Low shelf","High shelf","High pass","Low pass"}[p.shape],[this,&p]{change([&]{p.shape=(p.shape+1)%5;});});
   btn(g,{695,422,94,53},"Bypass",[this,&p]{change([&]{p.bypass=!p.bypass;});},p.bypass,sun);
   label(g,{39,494,81,36},"Join",15,quiet);
   for(int i=0;i<4;++i)btn(g,{125+124*i,494,117,36},StringArray{"Independent","Linear","Exponential","Reverse exp"}[i],[this,&p,i]{change([&]{p.join=i;});},p.join==i);
   if(p.join>=2)knob(g,{626,487,148,48},"Bend",p.bend,.15f,8);
   btn(g,{799,494,150,36},"Delete point",[this]{erase();});
   label(g,{41,542,902,26},"Join connects to the next active point on the right. Independent uses width and filter shape. Space plays or stops.",14,quiet);
  }else{
   btn(g,{36,419,99,32},"Volume",[this]{change([&]{config.volume=!config.volume;});},config.volume,mint);
   btn(g,{142,419,109,32},"Overlap EQ",[this]{change([&]{config.spectral=!config.spectral;});},config.spectral,mint);
   btn(g,{258,419,118,32},config.limit?"Limiter":"Compressor",[this]{change([&]{config.limit=!config.limit;});},config.limit);
   btn(g,{383,419,94,32},config.rms?"RMS":"Peak",[this]{change([&]{config.rms=!config.rms;});},config.rms);
   btn(g,{484,419,126,32},"Pencil range",[this]{pencil=!pencil;repaint();},pencil,sun);
   btn(g,{617,419,104,32},"All bands",[this]{zone=-1;repaint();},zone==-1);
   if(config.sections){
    btn(g,{728,419,108,32},zone<0?"Section 1":"Section "+String(zone+1),[this]{zone=(zone+1)%config.sections;repaint();},zone>=0);
    if(zone>=0)btn(g,{843,419,108,32},"Delete",[this]{erase();});
   }
   auto& z=zone<0?config.whole:config.zones[zone];
   knob(g,{36,461,125,49},"Threshold",z.threshold,-72,0," dB");
   knob(g,{169,461,118,49},"Max duck",z.depth,0,48," dB");
   if(!config.limit)knob(g,{295,461,103,49},"Ratio",z.ratio,1,32," : 1",true);
   else knob(g,{295,461,103,49},"Ceiling",config.ceiling,-36,0," dB");
   knob(g,{406,461,116,49},"Attack",z.attack,.1f,200," ms",true);
   knob(g,{530,461,119,49},"Release",z.release,5,2000," ms",true);
   knob(g,{657,461,141,49},"Key trim",config.drive,-24,36," dB");
   knob(g,{806,461,145,49},"Output",config.trim,-24,12," dB");
   if(zone>=0){
    btn(g,{36,526,99,35},z.enabled?"On":"Off",[this,&z]{change([&]{z.enabled=!z.enabled;});},z.enabled,mint);
    btn(g,{142,526,135,35},StringArray{"Range gain","High pass","Low pass","Low shelf","High shelf"}[z.filter],[this,&z]{change([&]{z.filter=(z.filter+1)%5;});});
    knob(g,{286,518,130,50},"Section gain",z.gain,-36,18," dB");
    label(g,{432,525,245,36},hz(z.low)+"   to   "+hz(z.high),15,mint,true);
    label(g,{674,525,275,36},"Drag either edge to resize.",14,quiet);
   }else label(g,{37,521,900,43},pencil?"Drag in the graph to draw a frequency range. Up to 16 sections. Later sections take priority.":"All bands sets the volume detector and uncovered frequencies. Draw sections for local EQ and ducking.",15,quiet);
  }
 }
 void paint(Graphics& g)override{
  scale=std::min(getWidth()/float(width),getHeight()/float(height));g.fillAll(back);
  g.addTransform(AffineTransform::scale(scale));actions.clear();header(g);drawGraph(g);controls(g);
 }
 XY at(const MouseEvent& e)const{return (e.position/scale).roundToInt();}
 int findPoint(XY at)const{
  int closest=-1;float best=15;
  for(int i=0;i<config.count;++i){auto& b=config.bands[i];float d=std::hypot(float(at.x-xpos(b.hz)),float(at.y-ypos(b.db)));
   if(d<best){best=d;closest=i;}
  }
  return closest;
 }
 void mouseMove(const MouseEvent& e)override{
  auto p=at(e);bool inside=graph.contains(p);bool slide=false;
  for(auto& a:actions)if(a.b.contains(p)&&a.move)slide=true;
  if(inside&&fx->dynamics&&zone>=0&&!pencil){auto& z=config.zones[zone];slide=std::min(std::abs(xpos(z.low)-p.x),std::abs(xpos(z.high)-p.x))<8;}
  setMouseCursor(slide?MouseCursor::LeftRightResizeCursor:inside?(!fx->dynamics&&findPoint(p)>=0?MouseCursor::DraggingHandCursor:MouseCursor::CrosshairCursor):MouseCursor::NormalCursor);
 }
 void mouseDown(const MouseEvent& e)override{
  grabKeyboardFocus();selected={};auto p=at(e);
  for(auto& a:actions)if(a.b.contains(p)){selected=a;if(selected.click)selected.click();if(selected.move)mouseDrag(e);return;}
  if(!graph.contains(p))return;
  if(!fx->dynamics){
   int picked=findPoint(p);
   if(picked<0&&(config.count==20||e.mods.isPopupMenu()))return;
   remember();point=picked<0?config.count++:picked;
   if(picked<0)config.bands[point]={freq(p.x),gain(p.y)};
   if(e.mods.isPopupMenu())config.bands[point].bypass=!config.bands[point].bypass;
   else dragPoint=true;
   publish();return;
  }
  if(pencil&&config.sections<16){strokeStart=strokeEnd=p.x;repaint();return;}
  if(zone>=0){
   auto& z=config.zones[zone];if(std::abs(p.x-xpos(z.low))<8)edgeGrab=-1;
   else if(std::abs(p.x-xpos(z.high))<8)edgeGrab=1;
   if(edgeGrab){remember();return;}
  }
  zone=config.region(freq(p.x));repaint();
 }
 void mouseDrag(const MouseEvent& e)override{
  auto pt=at(e);if(selected.move){selected.move(std::clamp(float(pt.x-selected.b.getX())/selected.b.getWidth(),0.f,1.f));return;}
  if(dragPoint&&point>=0){
   auto& b=config.bands[point];b.hz=freq(pt.x);b.db=gain(pt.y);publish();
  }else if(strokeStart>=0){strokeEnd=std::clamp(pt.x,graph.getX(),graph.getRight());repaint();}
  else if(edgeGrab&&zone>=0){
   auto& z=config.zones[zone];if(edgeGrab<0)z.low=std::max(20.f,std::min(freq(pt.x),z.high-.05f));
   else z.high=std::min(20000.f,std::max(freq(pt.x),z.low+.05f));publish();
  }
 }
 void mouseUp(const MouseEvent&)override{
  if(strokeStart>=0&&std::abs(strokeStart-strokeEnd)>=5&&config.sections<16){
   remember();zone=config.sections++;auto& z=config.zones[zone];z=config.whole;
   z.low=freq(std::min(strokeStart,strokeEnd));z.high=freq(std::max(strokeStart,strokeEnd));pencil=false;config.spectral=true;publish();
  }
  dragPoint=false;edgeGrab=0;strokeStart=strokeEnd=-1;selected={};repaint();
 }
 void mouseWheelMove(const MouseEvent& e,const MouseWheelDetails& w)override{
  if(fx->dynamics||point<0||!graph.contains(at(e)))return;
  change([&]{auto& p=config.bands[point];p.q=std::clamp(p.q*std::exp2(w.deltaY*2),.15f,18.f);});
 }
};
}
