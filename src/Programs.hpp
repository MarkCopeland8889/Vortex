#pragma once
// Pad slot IDs never change as a grid expands. New rings get the next MIDI notes.
inline int padSlot(int row,int col){
 int last=std::max(row,col);return last<4?row*4+col:last*last+(row==last?last+col:row);
}
inline bool visiblePad(int slot,int side){return slot>=0&&slot<side*side;}
inline String padKeys(int side){
 return side==4?"1234QWERASDFZXCV":side==5?"12345QWERTASDFGZXCVB67890":"123456QWERTYASDFGHZXCVBN7890-=UIOP[]";
}
struct PadSettings {
 double lo=0,hi=1;float volume=0,pan=0,pitch=0,fine=0,attack=0,release=0;
 bool reverse=false,envelope=false,mute=false;int mode=0;
 std::array<Envelope,4> curves;
 void validate()const{
  require(finite(lo,0,1)&&finite(hi,0,1)&&hi>lo&&finite(volume,-72,12)&&finite(pan,-1,1)&&finite(pitch,-48,48)&&finite(fine,-100,100)&&finite(attack,0,10)&&finite(release,0,10)&&mode>=0&&mode<=2,"Invalid pad controls");
  for(auto& e:curves){double last=-1;for(auto& p:e.points){
   require(finite(p.at,0,1)&&last<p.at&&finite(p.db,0,1)&&finite(p.bend,-1,1),"Invalid sample curve");last=p.at;
  }}
 }
};
using Order=vector<int>;
using Passes=vector<Order>;
struct Variation {int shape=1,spread=0,style=0;bool custom=false;Order notes;};
struct Generator {
 int arpSpeed=8,strumSpeed=32;
 int voicing=0,inversion=0,grid=4,arp=0,strum=0,mode=0,direction=0,range=1,focus=0,extraA=3,extraS=3;
 bool rotate=false,build=false,advanced=false,reverse=false,quant=false;
 float swing=0,strumSwing=0,gate=.78f;double gridRecord=.25;
 std::map<int,vector<Variation>> keys;
 vector<Passes> lines{Passes{Order{}}};Passes strokes{Order{}};
 void validate()const{
  require(arpSpeed>0&&arpSpeed<=256&&strumSpeed>0&&strumSpeed<=256,"Invalid note spacing");
  require(voicing>=0&&voicing<=12&&inversion>=0&&inversion<=11&&grid>=4&&grid<=12&&arp>=0&&arp<=256&&strum>=0&&strum<=256&&mode>=0&&mode<=2&&direction>=0&&direction<=3&&range>=1&&range<=3&&focus>=0&&focus<=16&&finite(gate,.01,1)&&finite(swing,0,.95)&&finite(strumSwing,0,.95)&&finite(gridRecord,1./64,4),"Invalid generator settings");
  auto test=[](auto& p){require(!p.empty()&&p.size()<=16,"Expected 1 to 16 passes");for(auto& o:p){require(o.size()<=16,"Order too long");for(int n:o)require(n>=1&&n<=16,"Invalid order step");}};
  test(strokes);require(!lines.empty(),"Missing timeline");for(auto& l:lines)test(l);
  for(auto& [key,v]:keys){
   require(key>=0&&key<128&&!v.empty()&&v.size()<=16,"Invalid trigger");
   for(auto& a:v){require(a.shape>=0&&a.shape<=12&&a.spread>=0&&a.spread<12&&a.style>=0&&a.style<=3&&a.notes.size()<=16,"Invalid chord");for(int n:a.notes)require(n>=0&&n<128,"Invalid chord note");}
  }
 }
};
