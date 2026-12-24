#pragma once
namespace va {
inline void Studio::magnet(Graphics& g,Box b,bool& state){
 auto ink=state?back:quiet;
 box(g,b,state?violet:b.contains(mouse)?edge:rail,5);
 int x=b.getCentreX(),y=b.getCentreY()-1;
 Path p;p.startNewSubPath(x-6.f,y-6.f);p.lineTo(x-6.f,y+1.f);
 p.cubicTo(x-6.f,y+10.f,x+6.f,y+10.f,x+6.f,y+1.f);p.lineTo(x+6.f,y-6.f);
 g.setColour(ink);g.strokePath(p,PathStrokeType(3.6f));
 for(int dx:{-8,4})rule(g,x+dx,y-3,4,1,state?violet:rail);
 bind(b,state?"Snap on / Click for free movement":"Snap off / Click to align edits to grid",[&state]{state=!state;});
}
// All snaps use the song time of the actual edge. A negative unit means one
// measure of the active time signature. Zero means continuous motion.
inline double Studio::alignTime(double v,double unit,double base,double limit,double low)const{
 limit=std::max(low,limit);v=std::clamp(v,low,limit);
 if(unit==0)return v;
 double target=base+v;
 auto section=song.atBeat(target);
 double stride=unit<0?section.bar():unit;
 double left=section.at+std::floor((target-section.at)/stride+1.e-9)*stride;
 double right=left+stride;
 auto next=std::upper_bound(song.sections.begin(),song.sections.end(),target,[](double at,const Section& q){return at<q.at;});
 if(next!=song.sections.end())right=std::min(right,next->at);
 double edge=std::max(base+low,left);
 if(right<=base+limit+1.e-8&&right-target<=target-edge+1.e-8)edge=right;
 return std::clamp(edge-base,low,limit);
}
inline Note Studio::dragResult(Note n,const Region& c,Gesture kind,double beats,int semitones)const{
 auto unit=rollSnap?rollGrid:0.;
 auto align=[&](double value){return alignTime(value,unit,c.at,100000,-100000);};
 double originalEnd=n.at+n.len;
 if(kind==moveNotes){
  n.at=align(n.at+beats);
  n.pitch=std::clamp(n.pitch+semitones,0,127);
 }else if(kind==trimLeft){
  auto next=align(n.at+beats);
  if(originalEnd-next>=.000001&&originalEnd-next<=100000){n.at=next;n.len=originalEnd-next;}
 }else if(kind==trimRight||kind==drawNote){
  auto end=align((kind==drawNote?n.at:originalEnd)+beats);
  if(end-n.at>=.000001)n.len=std::min(100000.,end-n.at);
 }
 return n;
}
inline Note Studio::movingNote(Note n,const Region& c)const{
 if(!noteGesture()||!moved||!notes.count(n.id))return n;
 if(gesture!=moveNotes)return dragResult(n,c,gesture,motionBeats,0);
 n.at=std::clamp(n.at+motionBeats,-100000.,100000.);
 n.pitch=std::clamp(n.pitch+motionPitch,0,127);
 return n;
}
inline void Studio::updateMotion(const Note& anchor,double beats,int semitones,bool final){
 if(!region()||!tr()||!moved)return;
 if(gesture==moveNotes){
  // The grabbed note owns the grid line. Chord offsets and human timing survive.
  auto snapped=dragResult(anchor,*region(),gesture,beats,semitones);
  beats=snapped.at-anchor.at;semitones=snapped.pitch-anchor.pitch;
 }else semitones=0;
 if(motionBeats==beats&&motionPitch==semitones&&!final)return;
 motionBeats=beats;motionPitch=semitones;
 if(final||recordRequest)return;
 if(!engine.running){
  if(gesture==moveNotes){
   auto n=movingNote(anchor,*region());audition(region()->audiblePart(n)?n.pitch:-1);
  }
  return;
 }
 audition(-1);
 auto track=*tr();auto& clip=*track.clip(focused);
 for(auto& note:clip.notes)note=movingNote(note,clip);
 auto& graph=*engine.newest;
 graph.strip(selected)->preview(song,&track,graph.rate);
 previewTrack=selected;
}
inline String Studio::gridName(double value){
 if(value<0)return "Bar";
 for(int i=1;i<=256;i*=2){
  if(std::abs(4./i-value)<1e-6)return "1/"+String(i);
  if(std::abs(8./(3*i)-value)<1e-6)return "1/"+String(i)+"T";
  if(std::abs(6./i-value)<1e-6)return "1/"+String(i)+".";
 }
 return "Free";
}
inline void Studio::chooseGrid(double& value){
 PopupMenu pop;vector<double> list;
 if(&value!=&quantGrid){pop.addItem(100,"Bar (follow meter)",true,value<0);pop.addSeparator();}
 for(int i=0;i<3;++i){
  PopupMenu m;
  for(int div=1;div<=128;div*=2){
   double v=(i==0?4.:i==1?8./3:6.)/div;list.push_back(v);
   m.addItem((int)list.size(),gridName(v),true,std::abs(value-v)<1e-6);
  }
  if(!i){for(int j=1;j<=8;++j)pop.addItem(j,gridName(list[j-1]),true,value==list[j-1]);}
  else pop.addSubMenu(i==1?"Triplet":"Dotted",m);
 }
 int i=pop.show();if(i==100)value=-1;else if(i)value=list[i-1];
}
// Same taper and inverse for the channel header and both mixers.
inline float Studio::faderDb(float p){
 p=std::clamp(p,0.f,1.f);
 if(p<.0625f)return -72.f+192.f*p;
 if(p<=.25f)return -3.75f/p;
 if(p<=.75f)return 5.f-20.f*std::exp2(-4.f*(p-.25f));
 return 2.f*(std::pow(7.f,4.f*(p-.75f))-1.f);
}
inline float Studio::faderPos(float db){
 db=std::clamp(db,-72.f,12.f);
 if(db<-60)return (db+72.f)/192.f;
 if(db<=-15)return -3.75f/db;
 if(db<=0)return .25f-.25f*std::log2((5.f-db)/20.f);
 return .75f+.25f*std::log1p(.5f*db)/std::log(7.f);
}
inline void Studio::gainEdit(int id,float value){
 require(!recordRequest,"Finish the current take first");
 require(finite(value,-72,12),"Enter a value from -72 to +12 dB");
 if((id?song.track(id)->db:song.master)!=value){
  doc.edit("Gain",[&](Song& s){(id?s.track(id)->db:s.master)=value;});
  autosaveCountdown=35;
 }
 auto* graph=engine.newest;
 if(id)graph->strip(id)->db=value;else graph->volume=value;
 (id?graph->strip(id)->mod:graph->mod).targets.front().value=value;
 say((id?song.track(id)->name:String("Master"))+"   "+number(value,2)+" dB");
}
inline void Studio::levelControl(Box area,Box value,int id,float db,bool vertical){
 auto type=[=,this]{
  auto text=input("Gain in dB  (-72 to +12)",number(db,2)).trim().toLowerCase();
  if(text.isEmpty())return;
  if(text.endsWith("db"))text=text.dropLastCharacters(2).trim();
  if(text=="-inf"){gainEdit(id,-72);return;}
  auto chars=text.toStdString();char* end=nullptr;
  float v=std::strtof(chars.c_str(),&end);
  require(end!=chars.c_str()&&!*end,"Enter a number in dB");gainEdit(id,v);
 };
 bind(area,"Gain / Drag to set, Shift for 0.01 dB, double-click for unity",[=,this]{
  if(right){type();return;}
  if(twice){gainEdit(id,0);return;}
  require(!recordRequest,"Finish the current take first");
  auto monitor=[=,this](float v){if(id)engine.newest->strip(id)->db=v;else engine.newest->volume=v;};
  rollback=[=]{monitor(db);};
  drag=[=,this](int dx,int dy,bool end){
   float p=vertical?float(area.getBottom()-6-mouse.y)/std::max(1,area.getHeight()-12):
                     float(mouse.x-area.getX()-2)/std::max(1,area.getWidth()-4);
   int pixels=vertical?-dy:dx-dy;
   float v=shift?std::clamp(db+pixels*.01f,-72.f,12.f):faderDb(p);
   if(!shift&&std::abs(v)<.12f)v=0;
   if(end)gainEdit(id,v);else monitor(v);
  };
 },MouseCursor::PointingHandCursor);
 bind(value,"Type gain in dB",type,MouseCursor::IBeamCursor);
}
inline void Studio::gainBar(Graphics& g,Box area,int id,RGB tint){
 auto* graph=engine.newest;
 float db=id?graph->strip(id)->db.load():graph->volume.load();
 int a=area.getX(),w=area.getWidth(),cy=area.getCentreY();
 rule(g,a,cy-2,w,4,back);
 int pos=roundToInt((w-4)*faderPos(db));
 rule(g,a,cy-1,pos,2,tint);
 rule(g,a+roundToInt((w-4)*.75f)+1,cy-4,1,8,quiet);
 box(g,{a+pos,cy-6,4,12},white,2);
 auto val=area.translated(0,-21);
 center(g,val,db<=-72?String("-inf"):number(db,2),11.5,quiet,true);
 Box bounds{0,131,split,rowsBottom-131};
 levelControl(area.getIntersection(bounds),val.getIntersection(bounds),id,db,false);
}
inline void Studio::pickTarget(int id){
 auto& targets=targetsFor(id);PopupMenu picker;std::map<String,vector<int>> sections;
 auto& selectedKey=targetKeys[id];auto& lanes=automations(song,id);
 auto item=[&](PopupMenu& m,int i){
  auto& t=targets[i];auto* l=lanes.find(t.key);
  m.addItem(i+1,t.name+(l&&!l->points.empty()?"  *":""),true,selectedKey==t.key);
 };
 for(int i=0;i<int(targets.size());++i){
  if(targets[i].section.isEmpty())item(picker,i);else sections[targets[i].section].push_back(i);
 }
 picker.addSeparator();picker.addItem(1000000,"Find a parameter...");PopupMenu inserts;
 for(auto& [title,indices]:sections){
  PopupMenu sub;
  if(indices.size()>40){
   std::map<String,vector<int>> letters;
   for(int i:indices)letters[targets[i].name.substring(0,1).toUpperCase()].push_back(i);
   for(auto& [c,ids]:letters){PopupMenu group;for(int i:ids)item(group,i);sub.addSubMenu(c,group);}
  }else for(int i:indices)item(sub,i);
  if(title.startsWith("Insert "))inserts.addSubMenu(title.substring(7),sub);
  else picker.addSubMenu(title,sub);
 }
 if(inserts.getNumItems())picker.addSubMenu("Inserts",inserts);
 int k=picker.show();
 if(k==1000000){
  String term=input("Find an automation parameter",{});if(term.isEmpty())return;
  StringArray names;vector<String> keys;
  for(auto& t:targets){
   auto title=t.section.isEmpty()?t.name:t.section+" / "+t.name;
   if(title.containsIgnoreCase(term)){names.add(title);keys.push_back(t.key);}
  }
  require(!names.isEmpty(),"No matching automatable parameter");
  auto j=menu(names);if(j>=0)selectedKey=keys[j];
 }else if(k>0)selectedKey=targets[k-1].key;
}
inline void Studio::drawLane(Graphics& g,int id,int y,RGB tint){
 if(!automation||y+automationH<=131||y>=rowsBottom)return;
 auto& targets=targetsFor(id);auto& key=targetKeys[id];
 if(key.isEmpty())key=id?"volume":"tempo";
 auto it=std::find_if(targets.begin(),targets.end(),[&](auto& q){return q.key==key;});
 if(it==targets.end()){it=targets.begin();key=it->key;}
 auto param=*it;bool tempo=key=="tempo";
 auto* env=automations(song,id).find(key);
 bool on=!env||env->enabled;
 auto area=Box{0,y,edgeX,automationH-1}.getIntersection({0,131,edgeX,rowsBottom-131});
 box(g,{0,y,split,automationH-1},RGB(0xff20222d));box(g,{split,y,edgeX-split,automationH-1},back.withAlpha(.74f));
 auto btn=[&](Box b,String text,Fn fn,bool active=false){
  if(b.getCentreY()<131||b.getCentreY()>=rowsBottom)return;
  button(g,b,text,fn,active,tint);hits.back().area=hits.back().area.getIntersection(area);
 };
 auto shown=param.section.startsWith("Insert ")?param.section.upToFirstOccurrenceOf(" /",false,false)+"  /  "+param.name:param.name;
 btn({14,y+5,split-28,25},shown+"  "+String::charToString(0x25be),[this,id]{pickTarget(id);},true);
 float base=param.norm(param.value);
 auto value=[&](double at){
  if(tempo)return param.norm(float(song.atBeat(at).tempo));
  return env?env->at(at,base):base;
 };
 if(tempo) {
  btn({14,y+34,85,23},number(song.atBeat(engine.beat).tempo,1)+" bpm",[this]{
   auto q=song.atBeat(engine.beat);auto v=input("Tempo at this bar",number(q.tempo,2));if(v.isNotEmpty())edit("Tempo",[&](Song& s){s.setSection({q.barAt(engine.beat),v.getDoubleValue(),q.num,q.den});});
  });
  label(g,{109,y+34,split-118,23},"Per bar",12,quiet);
 }else{
  btn({14,y+34,53,22},on?"Read":"Off",[=,this]{edit("Automation playback",[&](Song& s){automations(s,id).get(key,param.name).enabled=!on;});},on);
  btn({72,y+34,68,22},StringArray{"Linear","Step","Smooth"}[env?env->shape:0],[=,this]{
   int i=menu({"Linear","Step","Smooth","-","Clear this lane"});if(i<0)return;
   edit("Automation curve",[&](Song& s){auto& a=automations(s,id).get(key,param.name);if(i==4)a.points.clear();else a.shape=i;});
  });
  label(g,{148,y+34,split-150,22},number(param.map(value(engine.beat)),2),12,quiet);
 }
 auto graph=area.withTrimmedLeft(split);
 Graphics::ScopedSaveState state(g);g.reduceClipRegion(graph);
 auto pos=[&](float v){return y+7+roundToInt((1-v)*(automationH-15));};
 auto line=on?tint:dim;
 if(key=="pan"||key=="volume")rule(g,split,pos(param.norm(0)),edgeX-split,1,edge);
 if(!tempo){
  curveField(g,{split,y+7,edgeX-split,automationH-15},line,{id,-1,0,key,param.name},env?*env:Envelope{key,param.name},base,leftBeat,px);
  return;
 }
 Path path;path.startNewSubPath(float(split),float(pos(value(leftBeat))));
 for(int x=split+1;x<edgeX;x+=2)path.lineTo(float(x),float(pos(value(xBeat(x)))));
 g.setColour(line);g.strokePath(path,PathStrokeType(1.65f));
 double hit=-1;int near=9;
 auto point=[&](double at,float v){
  int x=beatX(at),py=pos(v);if(x<split-5||x>edgeX)return;
  int distance=std::max(std::abs(mouse.x-x),std::abs(mouse.y-py));
  if(distance<near){near=distance;hit=at;}
  dot(g,x,py,4,distance<9?white:line);
 };
 if(tempo){point(0,param.norm(float(song.bpm)));for(auto q:song.sections)point(q.at,param.norm(float(q.tempo)));}
 else if(env)for(auto p:env->points)point(p.at,p.db);
 bind(graph,"Click to add a point / Drag to move / Right-click to delete",[=,this]{
  if(right&&hit<0)return;
  auto apply=[=,this](bool remove){
   auto beat=snap(xBeat(mouse.x));float value=std::clamp(1.f-(mouse.y-y-7.f)/(automationH-15),0.f,1.f);
   edit(tempo?"Tempo change":"Automation / "+param.name,[&](Song& s){
    if(tempo){
     auto q=s.atBeat(hit>=0?hit:beat);int bar=q.barAt(hit>=0?hit:beat);
     s.setSection({bar,std::round(param.map(value)),q.num,q.den},remove);
    }else{
     auto& a=automations(s,id).get(key,param.name);
     if(hit>=0)std::erase_if(a.points,[&](auto p){return p.at==hit;});
     if(!remove)a.insert(beat,value);
    }
   });
  };
  if(right){apply(true);return;}
  drag=[=,this](int,int,bool end){
   if(end){if(hit<0||moved)apply(false);}
   else say(param.name+"   "+number(param.map(std::clamp(1.f-(mouse.y-y-7.f)/(automationH-15),0.f,1.f)),2)+"   /   Beat "+number(snap(xBeat(mouse.x)),3));
  };
 });
 if(drag&&graph.contains(downAt)&&graph.contains(mouse))dot(g,beatX(snap(xBeat(mouse.x))),mouse.y,5,white);
}
inline void Studio::rangeSelect(int anchor,int last,const std::set<int>& seed){
 trackSelection=seed;regions.clear();int first=song.index(anchor);
 if(first<0)return;
 for(int i=std::min(first,last);i<=std::max(first,last);++i)trackSelection.insert(song.tracks[i].id);
 for(auto& t:song.tracks)if(trackSelection.count(t.id))for(auto& r:t.clips)regions.insert(r.id);
 say(String(trackSelection.size())+" tracks selected");
}
inline void Studio::selectBox(std::set<int> seed){
 regions=std::move(seed);trackSelection.clear();int first=0,owner=0;
 Box area=Box::leftTopRightBottom(std::min(mouse.x,downAt.x),std::min(mouse.y,downAt.y),std::max(mouse.x,downAt.x)+1,std::max(mouse.y,downAt.y)+1);
 for(int i=0;i<(int)song.tracks.size();++i){
  auto& t=song.tracks[i];
  for(auto& r:t.clips)if(area.intersects(Box{beatX(r.at),rowTop(i),std::max(2,roundToInt(r.len*px)),rowH(t.id)})){
   regions.insert(r.id);trackSelection.insert(t.id);if(!first){first=r.id;owner=t.id;}
  }
 }
 if(first&&!recordRequest){int old=selected;if(old!=owner){releaseKeys();armed=false;fxIndex=0;}selected=owner;engine.selected=owner;focused=first;}
 say(String(regions.size())+" regions selected");
}
inline void Studio::changeOctave(int n){
 releaseKeys();octave=std::clamp(n,0,8);
 keyTop=std::min(127,(octave+1)*12+std::max(3,(bottom-72)/28));
}
inline void Studio::fitRoll(){
 if(!region())return;
 auto [left,right]=region()->noteExtent();
 rollLeft=left;rollZoom=region()->len/(right-left);
}
inline void Studio::panRoll(double left){
 if(!region())return;
 auto [begin,end]=region()->noteExtent();
 rollLeft=std::clamp(left,begin,std::max(begin,end-region()->len/rollZoom));
}
inline void Studio::zoomRoll(int x,double factor){
 if(drag||!region()||region()->audio||edgeX<=74||factor<=0)return;
 auto len=region()->len;
 auto fraction=std::clamp(double(x-74)/(edgeX-74),0.,1.);
 auto at=rollLeft+len/rollZoom*fraction;
 auto [begin,end]=region()->noteExtent();
 rollZoom=std::clamp(rollZoom*factor,len/(end-begin)/16.,std::max(1.,std::min(65536.,len*8)));
 panRoll(at-len/rollZoom*fraction);
 repaint();
}
inline void Studio::mouseMagnify(const MouseEvent& e,float scale){
 if(!home&&dock==piano&&e.y>rowsBottom&&e.x<edgeX)zoomRoll(e.x,scale);
}
inline void Studio::quantOptions(){
 PopupMenu pop,strength,swing,which;
 for(int i=1;i<=10;++i)strength.addItem(i,String(i*10)+"%",true,i==roundToInt(quantStrength*10));
 for(int i=0;i<=5;++i)swing.addItem(11+i,String(50+i*5)+"%",true,i==roundToInt(quantSwing*10));
 for(int i=0;i<3;++i)which.addItem(20+i,StringArray{"Starts","Ends","Starts and ends"}[i],true,i==quantMode);
 pop.addItem(30,"Grid     "+gridName(quantGrid));pop.addSubMenu("Strength",strength);pop.addSubMenu("Swing",swing);pop.addSubMenu("Timing",which);
 pop.addItem(31,"All notes in region",true,quantAll);pop.addItem(32,"Selected notes if any",true,!quantAll);
 int i=pop.show();if(!i)return;
 if(i<=10)quantStrength=.1*i;else if(i<=16)quantSwing=.1*(i-11);else if(i<=22)quantMode=i-20;else if(i==30)chooseGrid(quantGrid);else quantAll=i==31;
}
inline void Studio::legato(int mode){
 require(region()&&!region()->audio,"Choose a MIDI region");
 if(mode<0)mode=menu({"Same pitch   /   next note in each row","Any pitch   /   next chord or note"});
 if(mode<0)return;
 timingEdit(mode?"Legato across pitches":"Legato by pitch",[&](Song& s){
  auto& data=s.track(selected)->clip(focused)->notes;
  std::array<vector<double>,129> starts;
  for(auto& n:data)starts[mode?128:n.pitch].push_back(n.at);
  for(auto& v:starts)std::sort(v.begin(),v.end());
  for(auto& n:data)if(notes.empty()||notes.count(n.id)){
   auto& v=starts[mode?128:n.pitch];auto it=std::upper_bound(v.begin(),v.end(),n.at+.0000009);
   if(it!=v.end()){n.len=std::min(100000.,*it-n.at);n.tie=0;}
  }
 });
}
inline void Studio::quantize(){
 require(region()&&!region()->audio,"Select a MIDI region");
 auto align=[&](double v){
  double pair=2*quantGrid*std::floor(v/(2*quantGrid));
  double target=pair;
  for(auto x:{pair+quantGrid*(1+quantSwing),pair+2*quantGrid})if(std::abs(x-v)<=std::abs(target-v))target=x;
  return v+(target-v)*quantStrength;
 };
 timingEdit("Quantized "+gridName(quantGrid)+" at "+number(quantStrength*100,0)+"%",[&](Song& s){
  auto& c=*s.track(selected)->clip(focused);
  for(auto& n:c.notes)if(quantAll||notes.empty()||notes.count(n.id)){
   double end=n.at+n.len;
   if(quantMode!=1)n.at=std::clamp(align(n.at),-100000.,100000.);
   if(quantMode!=0)n.len=std::max(std::min(.015625,n.len),align(end)-n.at);
   n.len=std::min(n.len,100000.);
  }
 });
}
inline void Studio::transpose(int steps,bool all){
 if(!steps)return;
 require(region()&&!region()->audio&&steps>=-127&&steps<=127,"Choose a MIDI region and a semitone change between -127 and 127");
 timingEdit("Transposed "+String(steps)+" semitones",[&](Song& s){
  for(auto& n:s.track(selected)->clip(focused)->notes)if(all||notes.empty()||notes.count(n.id)){
   n.pitch+=steps;require(n.pitch>=0&&n.pitch<128,"Transposition would exceed the MIDI range");
  }
 });
 if(all||notes.empty())keyTop=std::clamp(keyTop+steps,0,127);
}
}
