#pragma once
#include "Transport.hpp"
namespace va {
using Box=Rectangle<int>;
using RGB=Colour;
using Fn=std::function<void()>;
using Drag=std::function<void(int,int,bool)>;
inline const RGB back{0xff14151b},panel{0xff1f2029},deck{0xff252631},rail{0xff2d2f3b},edge{0xff393b47},white{0xffeeeef6},quiet{0xffa6a8ba},dim{0xff808398},violet{0xffb19aff},mint{0xff70e1bb},red{0xffff737e},sun{0xffffc06b};
inline const StringArray keyNames{"C","C#","D","Eb","E","F","F#","G","Ab","A","Bb","B"};
inline void box(Graphics& g,Box b,RGB c,float radius=0){
 if(b.isEmpty())return;g.setColour(c);if(radius)g.fillRoundedRectangle(b.toFloat(),radius);else g.fillRect(b);
}
inline void stroke(Graphics& g,Box b,RGB c,float r=0,float width=1){
 if(b.isEmpty())return;g.setColour(c);g.drawRoundedRectangle(b.toFloat().reduced(width/2),r,width);
}
inline void label(Graphics& g,Box b,const String& text,float size=14,RGB c=white,bool bold=false,int align=Justification::centredLeft,bool mono=false){
 if(b.getWidth()<3||b.getHeight()<2)return;
 if(!mono&&size<20)size*=1.11f;
 g.setColour(c);g.setFont(FontOptions(mono?"Consolas":"Segoe UI",size,bold?Font::bold:Font::plain));
 g.drawText(text,b,align,true);
}
inline void center(Graphics& g,Box b,String s,float size=14,RGB c=white,bool bold=false){label(g,b,s,size,c,bold,Justification::centred);}
inline void rule(Graphics& g,int x,int y,int w,int h,RGB c=edge){box(g,{x,y,w,h},c);}
inline void dot(Graphics& g,int x,int y,int radius,RGB c){g.setColour(c);g.fillEllipse(float(x-radius),float(y-radius),float(radius*2),float(radius*2));}
inline void mark(Graphics& g,Box b){
 Graphics::ScopedSaveState sc(g);auto z=b.toFloat();float r=z.getWidth()*.5f;
 for(int i=0;i<9;++i){
  Path path;path.addEllipse(-r*.85f,-r*.35f,r*1.70f,r*.70f);
  g.setColour(violet.interpolatedWith(mint,.65f*i/9.f));
  g.strokePath(path,PathStrokeType(std::max(1.1f,r*.074f)),AffineTransform::rotation(i*.34f).translated(z.getCentreX(),z.getCentreY()));
 }
}
inline void ribbon(Graphics& g,Box b){
 Graphics::ScopedSaveState clip(g);g.reduceClipRegion(b);
 for(int i=0;i<55;++i){
  float a=i/54.f;Path p;
  for(int j=0;j<=b.getWidth();j+=2){
   double u=double(j)/b.getWidth();float h=(float)(.22*std::sin(u*8+a*3)+.11*std::sin(u*14-a*5)+.07*std::sin(u*17+2)+.28*(a-.5));
   float x=float(j+b.getX()),y=b.getCentreY()+h*b.getHeight();
   if(!j)p.startNewSubPath(x,y);else p.lineTo(x,y);
  }
  g.setColour(mint.interpolatedWith(violet,a).withAlpha(.4f+.45f*a));g.strokePath(p,PathStrokeType(1.f));
 }
}
enum Icon{playIcon,pauseIcon,stopIcon,recIcon,backIcon,loopIcon,clickIcon,plusIcon,minusIcon,gearIcon,downIcon,menuIcon,keyboardIcon,folderIcon,exportIcon,undoIcon,redoIcon,mixIcon,waveIcon,drumIcon,curveIcon,closeIcon,saveIcon};
inline void icon(Graphics& g,Box b,Icon which,RGB c){
 Graphics::ScopedSaveState scoped(g);
 float s=std::min(b.getWidth(),b.getHeight())/20.f;
 g.addTransform(AffineTransform::scale(s).translated(b.getCentreX()-10*s,b.getCentreY()-10*s));g.setColour(c);
 Path p;auto line=[&](float x,float y,float a,float z){p.startNewSubPath(x,y);p.lineTo(a,z);};
 switch(which){
  case playIcon:p.addTriangle(5,2,18,10,5,18);g.fillPath(p);return;
  case pauseIcon:g.fillRoundedRectangle(4,3,4,14,1);g.fillRoundedRectangle(12,3,4,14,1);return;
  case stopIcon:g.fillRoundedRectangle(3,3,14,14,2);return;
  case recIcon:g.fillEllipse(2,2,16,16);return;
  case backIcon:p.addTriangle(16,3,6,10,16,17);g.fillPath(p);p.clear();line(4,3,4,17);break;
  case loopIcon:line(15,2,18,5);line(18,5,15,8);p.startNewSubPath(18,5);p.lineTo(6,5);p.quadraticTo(2,5,2,10);
   line(5,12,2,15);line(2,15,5,18);p.startNewSubPath(2,15);p.lineTo(14,15);p.quadraticTo(18,15,18,10);break;
  case clickIcon:p.addTriangle(4,17,9,3,14,17);line(9,13,17,4);line(4,17,16,17);break;
  case plusIcon:line(10,3,10,17);[[fallthrough]];case minusIcon:line(3,10,17,10);break;
  case gearIcon:p.addEllipse(3,3,14,14);p.addEllipse(7,7,6,6);for(int i=0;i<8;++i){float x=std::cos(i*.7854f),y=std::sin(i*.7854f);line(10+7*x,10+7*y,10+9*x,10+9*y);}break;
  case downIcon:line(5,8,10,13);line(10,13,15,8);break;
  case menuIcon:for(int i:{5,10,15})line(3,float(i),17,float(i));break;
  case keyboardIcon:p.addRoundedRectangle(1.5f,4,17,12,1.5f);for(int i:{6,10,14}){line(i,5,i,15);g.fillRect(i-1,5,3,5);}break;
  case folderIcon:p.startNewSubPath(2,16);p.lineTo(2,4);p.lineTo(8,4);p.lineTo(10,6);p.lineTo(18,6);p.lineTo(18,16);p.closeSubPath();line(2,9,18,9);break;
  case exportIcon:line(10,13,10,2);line(6,6,10,2);line(10,2,14,6);line(3,12,3,17);line(3,17,17,17);line(17,17,17,12);break;
  case undoIcon:case redoIcon:if(which==redoIcon)g.addTransform(AffineTransform(-1,0,20,0,1,0));line(6,3,2,7);line(2,7,6,11);p.startNewSubPath(2,7);p.lineTo(11,7);p.quadraticTo(17,7,17,15);break;
  case mixIcon:for(int i=0;i<3;++i){float x=4+i*6.f,y=i==1?6.f:12.f;line(x,3,x,17);g.fillRoundedRectangle(x-2.3f,y-2,4.6f,4,1);}break;
  case waveIcon:for(int i=-2;i<=2;++i){int a=i==0?8:std::abs(i)==2?2:5;line(10+i*4,10-a,10+i*4,10+a);}break;
  case drumIcon:for(int i:{2,11})for(int j:{2,11})p.addRoundedRectangle(float(i),float(j),6,6,1);break;
  case curveIcon:line(2,15,8,6);line(8,6,13,13);line(13,13,18,4);g.fillEllipse(6,4,4,4);g.fillEllipse(11,11,4,4);break;
  case closeIcon:line(4,4,16,16);line(4,16,16,4);break;
  case saveIcon:p.addRoundedRectangle(3,2,14,16,2);p.addRectangle(6.f,11.f,8.f,7.f);line(12,3,12,7);break;
 }
 g.strokePath(p,PathStrokeType(1.65f,PathStrokeType::curved,PathStrokeType::rounded));
}
inline void meter(Graphics& g,Box b,float level,bool vertical=false){
 box(g,b,back,1);if(level<=.0003)return;
 float p=std::clamp((toDb(level)+48.f)/48.f,0.f,1.f);
 auto f=vertical?b.removeFromBottom(roundToInt(b.getHeight()*p)):b.removeFromLeft(roundToInt(b.getWidth()*p));
 box(g,f,level>=1?red:level>.78?sun:mint,1);
}
}
