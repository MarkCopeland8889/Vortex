// Inside Transport. Three prepared maps let the owner change presets without
// touching the copy being used by the device. Runs contain no owning pointers.
std::array<PlayMap,3> playMaps;
int playWriting=2,playReading=0;
std::atomic<int> playMiddle{1};
void mapKeys(PlayMap data){
 playMaps[playWriting]=std::move(data);
 playWriting=playMiddle.exchange(playWriting|4)&3;
}
const Generator& options()const{return playMaps[playReading].settings;}
std::array<StepPosition,1152> progress{};
vector<Run> runs=vector<Run>(128); // Fixed at construction. All manual notes fit in one Arp run.
std::array<int,128> soundingCount{};
std::array<std::atomic<bool>,128> pressedKeys{};
std::array<std::atomic<int>,128> lastChord{};
std::atomic<int> lastInput{-1},lastPad{-1};
std::atomic<int> rateA{0},rateS{0};
int nextAttack=0,nextGroup=0,nextSlot=128;
Frame playClock=0;
bool pedalDown=false,physicalPedal=false,shiftDown=false;
uint32_t seedOrder=1847;
void resetPositions(int mask){
 for(auto& v:progress){
  if(mask&1)v.chord=0;
  if(mask&2)v.arp=v.line=0;
  if(mask&4)v.stroke=0;
 }
}
void clearRuns(){
 for(auto& r:runs)if(r.dest)r.dest=0;
 for(auto& key:pressedKeys)key=false;
 soundingCount.fill(0);pedalDown=physicalPedal=shiftDown=false;
}
void eventLog(const Run& r,const ActiveTone& tone,float v){
 Articulation art;
 if(!r.manual&&r.count>1){
  art.root=r.source%128;art.count=r.count;art.pass=r.tab;
  for(int k=0;k<r.count;++k)if(r.notes[k]==tone.key)art.rank=k;
  if(r.mode&&r.index>0)art.rank=r.sequence[r.index-1]%r.count;
  art.order=r.mode?std::max(0,r.index-1)%r.count:art.rank;
  int interval=(tone.key-art.root+132)%12;
  art.role=interval==0?sg::Root:interval==3||interval==4?sg::Third:interval==7?sg::Fifth:interval==10||interval==11?sg::Seventh:sg::Extension;
 }
 live->live(r.dest,tone.sound,v,-tone.id,art);
 auto& count=soundingCount[tone.sound];count=std::max(0,count+(v>0?1:-1));lit[tone.sound]=count>0;
 if(!capturing||take.audio||lead)return;
 if(take.events.size()<65000)take.events.push_back({take.used,tone.key,v,tone.id,0,r.group,art});
 else{take.full=true;overflow=true;}
}
void silence(Run& r,int i){
 if(auto& t=r.tones[i];t.id){eventLog(r,t,0);t.id=0;}
}
void retire(Run& r){
 for(int i=0;i<16;++i)silence(r,i);
 r.dest=0;
}
void attack(Run& r,int slot,int pitch,float v){
 silence(r,slot);
 auto* strip=live->strip(r.dest);if(!strip)return;
 int out=pitch+(strip->t.pitched()?transpose.load():0);
 if(out<0||out>127)return;
 if(++nextAttack>=1000000000)nextAttack=1;
 auto& tone=r.tones[slot];tone={nextAttack,pitch,out};eventLog(r,tone,v);
}
void pedal(Action a){
 (a.kind==Action::pedal?physicalPedal:shiftDown)=a.vel>0;
 pedalDown=physicalPedal||shiftDown;
 if(!pedalDown)for(auto& r:runs)if(r.dest){
  if(!r.down)retire(r);
  else if(r.manual&&r.mode!=1)for(int i=0;i<r.count;++i)if(!r.pressed[i])silence(r,i);
 }
}
int manualSlot(const Run& r){
 TriggerId key;
 for(int i=0;i<r.count;++i)key.add(r.notes[i]);
 for(int i=128;i<static_cast<int>(progress.size());++i){
  if(progress[i].id==key)return i;
  if(progress[i].id==TriggerId{}){progress[i].id=key;return i;}
 }
 int i=nextSlot++;if(nextSlot>=int(progress.size()))nextSlot=128;
 progress[i]={key};return i;
}
void makeOrder(Run& r){
 auto& g=options();
 bool arp=r.mode==1;
 int dir=arp?(r.legacy?order.load():g.direction):int(g.reverse);
 auto& tab=arp?g.lines[r.line%g.lines.size()]:g.strokes;
 auto& o=tab[r.pass%tab.size()];
 int length=r.count*(arp?(r.legacy?octaves.load():g.range):1);
 r.orderCount=r.index=0;
 auto append=[&](int n){if(n>=0&&n<length&&r.orderCount<int(r.sequence.size())&&r.notes[n%r.count]+n/r.count*12<=127)r.sequence[r.orderCount++]=n;};
 if(!o.empty()){
  for(int x:o)append(x-1);
  if(!arp||r.manual)for(int i=0;i<length;++i)if(std::find(o.begin(),o.end(),i+1)==o.end())append(i);
 }
 if(!r.orderCount){
  for(int i=0;i<length;++i)append(dir==1?length-1-i:i);
  if(dir==2)for(int i=length-2;i>0;--i)append(i);
  if(dir==3)for(int i=r.orderCount-1;i>0;--i){
   seedOrder=1664525*seedOrder+1013904223;
   std::swap(r.sequence[i],r.sequence[seedOrder%(i+1)]);
  }
 }
}
// Preserve the pulse when a key joins or leaves mid-cycle. For ranked
// patterns preserve the step. For ascending and descending use the last pitch.
void refreshHeld(Run& r){
 int step=r.index,last=r.tones[0].key;
 r.slot=manualSlot(r);makeOrder(r);
 if(!r.orderCount||!r.step)return;
 auto& g=options();auto& line=g.lines[r.line%g.lines.size()];
 auto dir=r.legacy?order.load():g.direction;
 if(dir>1||!line[r.pass%line.size()].empty()){r.index=std::min(step,r.orderCount);return;}
 while(r.index<r.orderCount){
  int n=r.sequence[r.index],pitch=r.notes[n%r.count]+12*(n/r.count);
  if(dir==1?pitch<last:pitch>last)break;
  ++r.index;
 }
}
void startRun(Run& r){
 r.starting=false;
 if(r.manual)r.slot=manualSlot(r);
 auto& g=options();auto& counter=progress[r.slot];
 if(r.mode==1){
  if(g.mode==2){r.line=counter.line%int(g.lines.size());counter.line=(r.line+1)%int(g.lines.size());}
  if(g.mode==1){r.pass=counter.arp%int(g.lines[0].size());counter.arp=(r.pass+1)%int(g.lines[0].size());}
  if(moving&&!lead&&r.legacy){
   double unit=4./std::max(1,r.legacy?division.load():(rateA.load()?rateA.load():8));
   auto& s=live->song;double beatNow=s.beatAt(now,live->rate);
   auto first=std::ceil(beatNow/unit-1.e-8)*unit;
   r.due=playClock+std::max<Frame>(0,s.frame(first,live->rate)-now);
  }
 }else if(r.mode==2){
  r.pass=counter.stroke%int(g.strokes.size());counter.stroke=(r.pass+1)%int(g.strokes.size());
 }
 if(r.mode)makeOrder(r);
 else{
  for(int i=0;i<r.count;++i)attack(r,i,r.notes[i],r.levels[i]);
  r.finished=true;
 }
}
void handleKey(Action a){
 const int key=a.key;
 if(key<0||key>=128)return;
 bool hardware=!a.track,legacy=a.kind==Action::arpNote,raw=a.kind==Action::on&&!hardware;
 int src=key+(hardware?128:0)+(raw?256:0);
 int dest=capturing&&!take.audio?take.dest:(hardware?selected.load():a.track);
 auto* track=live->strip(dest);
 bool revoice=a.kind==Action::revoice;
 if(!revoice&&!raw)pressedKeys[key]=a.vel>0;
 if(a.vel<=0&&!revoice){
  for(auto& r:runs)if(r.dest&&r.down){
   if(!r.manual&&r.source!=src)continue;
   if(r.manual){
    if(r.source/128!=src/128)continue;
    int i=0;while(i<r.count&&r.notes[i]!=key)++i;
    if(i==r.count||!r.pressed[i])continue;
    if(r.mode==1&&r.count>1){
     for(int j=i+1;j<r.count;++j){r.notes[j-1]=r.notes[j];r.levels[j-1]=r.levels[j];}
     --r.count;r.pressed[r.count]=false;
     if(!r.starting)refreshHeld(r);
     continue;
    }
    r.pressed[i]=false;
    if(!pedalDown&&r.mode!=1)silence(r,i);
    if(std::any_of(r.pressed.begin(),r.pressed.begin()+r.count,[](bool x){return x;}))continue;
   }
   r.down=false;
   if(!pedalDown||r.legacy||(track&&track->t.sound==kit))retire(r);
   else if(r.mode==1){r.finished=true;r.gateOff=-1;}
  }
  return;
 }
 if(!track||!track->t.midi())return;
 auto& cfg=options();auto& choices=playMaps[playReading].shapes[key];
 bool assigned=!raw&&!legacy&&track->t.pitched()&&!choices.empty();
 auto& count=progress[key].chord;int tab=assigned?count%int(choices.size()):0;
 if(revoice)tab=assigned?lastChord[key].load()%int(choices.size()):0;
 else if(assigned){count=(tab+1)%int(choices.size());lastChord[key]=tab;}
 if(!raw)lastInput=key;
 if(track->t.sound==kit)lastPad=key-36;
 auto* chord=assigned?&choices[tab]:nullptr;
 int style=chord?chord->style:0;
 int mode=legacy?1:raw||!track->t.pitched()||style==3?0:style?style:rateA.load()?1:rateS.load()?2:0;
 bool manual=!assigned&&mode!=0;
 if(manual&&!revoice)for(auto& r:runs)
  if(r.dest==dest&&r.manual&&r.source/128==src/128&&r.mode==mode&&r.down&&
      ((r.starting&&r.due>=playClock)||mode==1)){
   if(mode==1){
    for(int j=0;j<r.count;++j)if(r.notes[j]==key){r.levels[j]=velocity(a.vel);r.pressed[j]=true;return;}
   }
   if(r.count==(mode==1?128:16))continue;
   int i=r.count++;while(i>0&&r.notes[i-1]>key){r.notes[i]=r.notes[i-1];r.levels[i]=r.levels[i-1];r.pressed[i]=r.pressed[i-1];--i;}
   r.notes[i]=key;r.pressed[i]=true;r.levels[i]=velocity(a.vel);
   if(!r.starting)refreshHeld(r);
   return;
  }
 for(auto& r:runs)if(r.dest&&r.source==src&&!r.manual){
  if(revoice&&r.down&&r.mode==0&&!mode&&r.dest==dest&&(!chord||chord->count)){
   // Keep common tones ringing when the voicing pad changes cells.
   int count=chord?chord->count:1;std::array<ActiveTone,16> keep{};
   for(int i=0;i<count;++i){
    int pitch=chord?chord->notes[i]:key;
    for(auto& t:r.tones)if(t.id&&t.key==pitch){keep[i]=t;t={};break;}
   }
   for(int i=0;i<r.count;++i)silence(r,i);
   r.tones=keep;r.count=count;
   for(int i=0;i<count;++i){r.notes[i]=chord?chord->notes[i]:key;if(!keep[i].id)attack(r,i,r.notes[i],velocity(a.vel));}
   return;
  }
  retire(r);
 }
 if(chord&&!chord->count)return;
 for(auto& r:runs)if(!r.dest){
  r=Run{};r.dest=dest;r.source=src;r.mode=mode;r.slot=key;r.tab=tab;r.manual=manual;r.legacy=legacy;
  if(++nextGroup>=1000000000)nextGroup=1;
  r.group=nextGroup;r.due=playClock+(manual&&!legacy?std::llround(live->rate*.020):0);
  r.count=assigned?chord->count:1;
  if(assigned)std::copy_n(chord->notes.begin(),r.count,r.notes.begin());else r.notes[0]=key;
  r.pressed.fill(true);r.levels.fill(velocity(a.vel));
  if(!manual)startRun(r);
  return;
 }
 overflow=true;
}
int processRuns(int n){
 auto& g=options();auto& s=live->song;
 for(auto& r:runs)if(r.dest&&!r.finished){
  if(r.starting&&r.due<=playClock)startRun(r);
  if(r.gateOff>=0&&std::llround(r.gateOff)<=playClock){silence(r,0);r.gateOff=-1;}
  if(!r.starting&&!r.finished&&std::llround(r.due)<=playClock){
   bool arp=r.mode==1;
   if(r.index>=r.orderCount){
    if(!arp){r.finished=true;continue;}
    if(g.mode!=1)r.pass=(r.pass+1)%int(g.lines[r.line%g.lines.size()].size());
    makeOrder(r);
   }
   if(!r.orderCount){r.finished=true;continue;}
   int which=r.sequence[r.index++],i=which%r.count,slot=arp?0:i;
   int denom=arp?(r.legacy?division.load():rateA.load()):rateS.load();
   double sw=arp?(r.legacy?swing.load():g.swing):g.strumSwing;
   double gap=4./(denom>0?denom:arp?g.arpSpeed:g.strumSpeed)*(1.+((r.step++%2)?-sw:sw));
   double beatNow=s.beatAt(now,live->rate);
   double dur=moving?double(s.frame(beatNow+gap,live->rate)-now):live->rate*60./s.atFrame(now,live->rate).tempo*gap;
   dur=std::max(1.,dur);
   if(!r.manual||r.pressed[i]||(!arp&&pedalDown)){
    float v=r.levels[i];if(!arp&&g.focus)v=std::clamp(v*(g.focus==i+1?1.18f:.81f),.001f,1.f);
    attack(r,slot,r.notes[i]+12*(which/r.count),v);
   }
   if(arp)r.gateOff=r.due+std::max(1.,dur*(r.legacy?gate.load():g.gate));
   r.due+=dur;
   if(!arp&&r.index==r.orderCount)r.finished=true;
  }
  if(!r.finished){
   auto next=r.gateOff>=0?std::min(r.due,r.gateOff):r.due;
   n=std::min(n,int(std::clamp<Frame>(std::llround(next)-playClock,1,n)));
  }
 }
 return n;
}
