#pragma once
namespace va {
// Cut is a deferred move. Validate both ends in one Document transaction.
inline void Studio::insertAction(int op,int choice){
 require(masterSelected||tr(),"Select a channel");
 int owner=masterSelected?0:selected;
 auto list=[](Song& s,int id)->vector<Fx>&{require(!id||s.track(id),"Missing insert source");return id?s.track(id)->inserts:s.inserts;};
 auto drop=[&](Song& s,int id,int instance){
  auto& chain=list(s,id);auto before=chain.size();
  std::erase_if(chain,[&](auto& f){return f.id==instance;});
  require(before>chain.size(),"Original insert no longer available");
  std::erase_if(automations(s,id).lanes,[&](auto& a){return a.target.startsWith("fx."+String(instance)+".");});
 };
 if(op!=5){
  require(fxIndex>=0&&fxIndex<int(list(song,owner).size()),"Select an insert");
  if((op==2||op==3)&&choice<0){
   AlertWindow a("Include this insert's automation?","",MessageBoxIconType::QuestionIcon,this);
   a.addButton("Settings only",1);a.addButton("Settings and automation",2);a.addButton("Cancel",0,KeyPress(KeyPress::escapeKey));
   choice=a.runModalLoop();
  }
  if(!choice)return;
  syncNative(true);
  auto fx=list(song,owner).at(fxIndex);
  if(op==4){edit("Removed insert",[&](Song& s){drop(s,owner,fx.id);});return;}
  vector<Envelope> lanes;
  if(op==1||choice==2)for(auto& lane:automations(song,owner).lanes)if(lane.target.startsWith("fx."+String(fx.id)+"."))lanes.push_back(lane);
  if(op!=3){copiedFX=fx;copiedLanes=lanes;cutOwner=op==1?owner:-1;cutProject=song.uid;say(op==1?"Cut insert   /   Paste to finish moving it":"Copied insert");return;}
  int index=fxIndex+1;
  edit("Duplicated insert",[&](Song& s){
   auto& chain=list(s,owner);fx.id=s.next++;chain.insert(chain.begin()+index,fx);
   for(auto& a:lanes){a.target="fx."+String(fx.id)+"."+a.target.fromFirstOccurrenceOf(".",false,false).fromFirstOccurrenceOf(".",false,false);automations(s,owner).lanes.push_back(a);}
  });fxIndex=index;return;
 }
 require(copiedFX.has_value(),"Copy an insert first");int target=0;
 bool moving=cutOwner>=0;
 if(moving)require(cutProject==song.uid,"Paste the cut insert within its original project");
 edit(moving?"Moved insert":"Pasted insert",[&](Song& s){
  auto fx=*copiedFX;auto lanes=copiedLanes;
  if(fx.name==dynamicsID){
   auto p=CurveFX::decode(fx.state);
   if(p.key&&(cutProject!=s.uid||p.key==owner||!s.track(p.key))){p.key=0;fx.bypass=true;fx.state=p.encode();}
  }
  if(moving){
   auto& v=list(s,cutOwner);auto f=std::find_if(v.begin(),v.end(),[&](auto& a){return a.id==fx.id&&a.name==fx.name;});
   require(f!=v.end(),"Cut source changed");fx=*f;lanes.clear();
   for(auto& a:automations(s,cutOwner).lanes)if(a.target.startsWith("fx."+String(fx.id)+"."))lanes.push_back(a);
   drop(s,cutOwner,fx.id);
  }else fx.id=s.next++;
  auto& chain=list(s,owner);target=int(chain.size());chain.push_back(fx);
  for(auto a:lanes){a.target="fx."+String(fx.id)+"."+a.target.fromFirstOccurrenceOf(".",false,false).fromFirstOccurrenceOf(".",false,false);automations(s,owner).lanes.push_back(a);}
 });
 if(moving){cutOwner=-1;copiedFX.reset();copiedLanes.clear();}
 fxIndex=target;scrollFX=0;dock=effects;
}
inline void Studio::pointAction(int op){
 auto ref=activeCurve;
 require(ref.track>=0&&(!ref.track||song.track(ref.track)),"Select an automation lane");
 Song view=song;auto a=ref.get(view);
 if(op<=3){
  require(!pickedPoints.empty(),"Select automation points");
  copyPoints.clear();for(auto p:a.points)if(pickedPoints.count(p.at))copyPoints.push_back(p);
  if(op==2){say("Copied "+String(copyPoints.size())+" points");return;}
 }
 if(op==1||op==4){
  if(pickedPoints.empty())return;
  std::erase_if(a.points,[&](Point p){return pickedPoints.count(p.at);});pickedPoints.clear();
 }else{
  require(!copyPoints.empty(),"Copy points first");
  double limit=ref.slot>=0?1:100000,span=copyPoints.back().at-copyPoints.front().at;
  require(span<=limit,"Selection exceeds the destination range");
  double start=op==3?copyPoints.back().at+(ref.slot>=0?.02:grid):ref.slot>=0?curveAt:engine.beat.load();
  start=std::clamp(start,0.,limit-span);pickedPoints.clear();
  for(auto p:copyPoints){
   p.at=std::clamp(start+(p.at-copyPoints.front().at),0.,limit);pickedPoints.insert(p.at);
   std::erase_if(a.points,[&](auto other){return std::abs(other.at-p.at)<1.e-7;});a.points.push_back(p);
  }
  std::sort(a.points.begin(),a.points.end(),[](auto p,auto q){return p.at<q.at;});
 }
 edit("Edited curve",[&](Song& s){ref.get(s)=a;});
}
inline void Studio::curveField(Graphics& g,Box b,RGB tint,CurveRef ref,Envelope env,float base,double start,double scale){
 bool current=activeCurve==ref;
 if(current&&curvePreview)env=*curvePreview;
 auto x=[=](double v){return b.getX()+roundToInt((v-start)*scale);};
 auto y=[=](float v){return b.getBottom()-roundToInt(v*b.getHeight());};
 auto at=[=](int i){return start+(i-b.getX())/scale;};
 auto value=[=](int i){return std::clamp((b.getBottom()-i)/float(b.getHeight()),0.f,1.f);};
 auto paint=env;paint.enabled=true;
 Path path;path.startNewSubPath(float(b.getX()),float(y(paint.at(start,base))));
 for(int i=b.getX()+1;i<=b.getRight();i+=2)path.lineTo(float(i),float(y(paint.at(at(i),base))));
 g.setColour(tint);g.strokePath(path,PathStrokeType(1.65f));
 for(auto p:env.points)if(x(p.at)>=b.getX()-5&&x(p.at)<=b.getRight()+5){
  if(current&&pickedPoints.count(p.at))dot(g,x(p.at),y(p.db),6,white);
  dot(g,x(p.at),y(p.db),4,tint);
 }
 if(current&&curveBox){Box area(downAt,mouse);box(g,area,violet.withAlpha(.18f));g.setColour(violet);g.drawRect(area);}
 auto hit=b.expanded(0,6).getIntersection(ref.slot<0?Box{split,131,edgeX-split,rowsBottom-131}:b.expanded(1,4));
 bind(hit,"Click to add / Box-select points / Bend a segment / Double-click to straighten",[=,this]{
  curveTouched=true;if(!current)pickedPoints.clear();activeCurve=ref;
  bool pad=ref.slot>=0;double maxAt=pad?1:100000;
  auto time=[=,this](int i){return std::clamp(pad?at(i):snap(at(i)),0.,maxAt);};
  curveAt=time(mouse.x);int near=-1,segment=-1;
  for(int i=0;i<int(env.points.size());++i){
   auto p=env.points[i];if(std::abs(mouse.x-x(p.at))<8&&std::abs(mouse.y-y(p.db))<9)near=i;
   if(i+1<int(env.points.size())&&p.at<at(mouse.x)&&env.points[i+1].at>at(mouse.x)&&std::abs(y(paint.at(at(mouse.x)))-mouse.y)<6)segment=i;
  }
  if(near>=0){
   auto pos=env.points[near].at;
   if(!shift&&!pickedPoints.count(pos))pickedPoints.clear();pickedPoints.insert(pos);
   if(right){pointAction(4);return;}
  }else if(segment>=0&&!shift&&(right||twice)){
   auto copy=env;copy.points[segment].bend=0;copy.shape=0;edit("Linear segment",[&](Song& s){ref.get(s)=copy;});return;
  }else if(right){if(pad&&!copyPoints.empty())pointAction(5);return;}
  bool bend=near<0&&segment>=0&&!shift;
  auto seed=pickedPoints;
  if(near<0&&!shift)pickedPoints.clear();
  drag=[=,this](int dx,int dy,bool finish){
   auto next=env;curveBox=false;
   if(near>=0&&moved){
    double pivot=env.points[near].at;
    double delta=std::clamp(time(x(pivot)+dx)-pivot,-*seed.begin(),maxAt-*seed.rbegin());
    next.points.clear();pickedPoints.clear();
    for(auto p:env.points)if(seed.count(p.at)){
     p.at=std::clamp(p.at+delta,0.,maxAt);p.db=std::clamp(p.db-dy/float(b.getHeight()),0.f,1.f);next.points.push_back(p);pickedPoints.insert(p.at);
    }
    for(auto p:env.points)if(!seed.count(p.at)&&!pickedPoints.count(p.at))next.points.push_back(p);
    std::sort(next.points.begin(),next.points.end(),[](auto p,auto q){return p.at<q.at;});
   }else if(bend&&moved){
    next.shape=0;auto& p=next.points[segment];p.bend=std::clamp(p.bend+(next.points[segment+1].db>p.db?-dy:dy)/32.f,-1.f,1.f);
   }else if(near<0&&moved){
    Box area(downAt,mouse);curveBox=!finish;pickedPoints=shift?seed:std::set<double>{};
    for(auto p:env.points)if(area.expanded(2).contains(x(p.at),y(p.db)))pickedPoints.insert(p.at);return;
   }else if(near<0&&finish){next.insert(curveAt,value(mouse.y));pickedPoints={curveAt};}
   else return;
   if(finish){curvePreview.reset();edit("Edited "+ref.name,[&](Song& s){ref.get(s)=next;});}else curvePreview=next;
  };
 });
}
}
