#pragma once
namespace va {
inline void Studio::button(Graphics& g,Box b,String text,Fn fn,bool on,RGB tint,String tip){
 bool hover=b.contains(mouse);
 box(g,b,on?tint: hover?edge:rail,5);
 center(g,b.reduced(3,0),text,13.5f,on?back:hover?white:RGB(0xffdbdbe8),true);
 bind(b,tip.isEmpty()?text:tip,std::move(fn));
}
inline void Studio::tool(Graphics& g,Box b,Icon which,String tip,Fn fn,bool active,RGB c){
 if(active||b.contains(mouse))box(g,b,active?c.withAlpha(.16f):edge,5);
 icon(g,b.withSizeKeepingCentre(18,18),which,c);
 bind(b,tip,std::move(fn));
}
inline void Studio::slider(Graphics& g,Box b,String name,float v,float lo,float hi,String unit,std::function<void(float)> set,RGB tint,String automationKey,std::function<void(float)> preview){
 if(sliderBox==b)v=sliderPreview;
 int w=b.getWidth();float percent=(v-lo)/(hi-lo);
 if(w<102)label(g,b.withHeight(19),name,11.5f,quiet,true);else label(g,b.withHeight(19).withTrimmedRight(52),name,13,quiet,true);
 if(w>=102)label(g,b.withHeight(19).withTrimmedLeft(w-64),number(v,std::abs(hi-lo)<=10?2:1)+unit,13,white,false,Justification::centredRight,true);
 auto railRect=b.withY(b.getBottom()-9).withHeight(4);
 box(g,railRect,edge,2);box(g,railRect.withWidth(roundToInt(w*percent)),tint,2);
 dot(g,b.getX()+roundToInt(w*percent),railRect.getCentreY(),4,white);
 bind(b,name+"   /   Drag to set or right-click to type"+(automationKey.isNotEmpty()?"   /   Shift + right-click for automation":""),[=,this]{
  if(right&&shift&&automationKey.isNotEmpty()){
   automation=true;targetKeys[masterSelected?0:selected]=automationKey;
   if(masterSelected)scrollY=0;else ensureTrack();return;
  }
  require(!recordRequest,"Finish recording first");
  if(right){auto r=input(name,number(v,3));if(r.isNotEmpty())set(std::clamp(r.getFloatValue(),lo,hi));return;}
  sliderBox=b;sliderPreview=v;rollback=[=]{if(preview)preview(v);};
  drag=[=,this](int,int,bool end){
   float value=shift?std::clamp(v+(mouse.x-downAt.x)*(hi-lo)/float(w*10),lo,hi):lo+(hi-lo)*std::clamp((mouse.x-b.getX())/float(w),0.f,1.f);
   if(end)set(value);else{
    sliderPreview=value;if(preview)preview(value);
    say(name+"   "+number(value,2)+unit);
   }
  };
 });
}
inline void Studio::dashboard(Graphics& g){
 int w=std::min(width-92,1100),x=(width-w)/2,top=std::max(30,(height-720)/2),hero=std::min(218,height/4);
 mark(g,{x-4,top,46,46});label(g,{x+50,top,w-445,44},"Vortex",30,white,true);
 button(g,{x+w-380,top+5,136,34},"Open safe copy",[this]{openFile({},true);},false,sun,"Open without inserts or VST3 instruments   Ctrl+Shift+O");
 button(g,{x+w-235,top+5,113,34},"Open song",[this]{openFile();});
 button(g,{x+w-112,top+5,112,34},"New song",[this]{make(3);},true);
 int y=top+72;
 Box demo{x,y,w,hero};
 box(g,demo,RGB(0xff26243b),12);
 {Graphics::ScopedSaveState sc(g);Path path;path.addRoundedRectangle(demo.toFloat(),12);g.reduceClipRegion(path);
 ribbon(g,demo.withTrimmedLeft(w*34/100).expanded(0,hero/10));
 ColourGradient grad(RGB(0xff26243b),float(x+w*.33),0,RGB(0x0026243b),float(x+w*.63),0,false);
 g.setGradientFill(grad);g.fillRect(demo.withTrimmedRight(w*33/100));}
 label(g,{x+32,y+hero/2-66,w/2,46},"Violet Hours",36,white,true);
 label(g,{x+34,y+hero/2-18,w/2,24},"7 tracks     /     104 BPM     /     A minor",16,RGB(0xffcac6de));
 button(g,{x+33,y+hero/2+25,148,34},"Open demo song",[this]{make(0);},true,mint);
 bind(demo,"Open the editable demo song",[this]{make(0);});
 y+=hero+26;
 label(g,{x,y,w/2,26},"Start from a template",20,white,true);y+=38;
 int tw=(w-28)/3;
 for(int i=0;i<3;++i){
  Box b{x+i*(tw+14),y,tw,69};box(g,b,b.contains(mouse)?rail:panel,7);
  auto color=i==0?violet:i==1?mint:sun;
  box(g,{b.getX()+15,y+14,41,41},color.withAlpha(.11f),8);
  icon(g,{b.getX()+24,y+23,23,23},i==0?keyboardIcon:i==1?drumIcon:plusIcon,color);
  label(g,{b.getX()+68,y+11,tw-75,23},StringArray{"Keys & voice","Beat sketch","Blank session"}[i],16,white,true);
  label(g,{b.getX()+68,y+35,tw-75,19},StringArray{"Piano and audio","Drums, bass and lead","One instrument track"}[i],13,quiet);
  bind(b,"Create a project",[this,i]{make(i+1);});
 }
 y+=97;label(g,{x,y,w-290,30},"Recent projects",20,white,true);
 button(g,{x+w-224,y,120,28},filter.isEmpty()?"Search songs":"Clear search",[this]{recentPage=0;filter=filter.isEmpty()?input("Find a project",{}):String();});
 button(g,{x+w-96,y,96,28},"Refresh",[this]{refreshFiles();});
 y+=42;rule(g,x,y,w,1);
 int found=0,skip=0,perPage=std::max(1,(height-55-y)/48);
 int matches=int(std::count_if(recent.begin(),recent.end(),[&](const File& f){return filter.isEmpty()||f.getFullPathName().containsIgnoreCase(filter);}));
 recentPage=std::clamp(recentPage,0,std::max(0,(matches-1)/perPage));
 if(matches>perPage){
  button(g,{x+w-414,y-42,82,28},"Previous",[this]{recentPage=std::max(0,recentPage-1);});
  button(g,{x+w-325,y-42,81,28},"Next",[this]{++recentPage;});
 }
 for(auto f:recent){
  if(filter.isNotEmpty()&&!f.getFullPathName().containsIgnoreCase(filter))continue;
  if(skip++<recentPage*perPage)continue;
  if(y+48>height-55)break;
  String title=f.getFileNameWithoutExtension();
  if(title=="Autosave")title="Recovery   /   "+f.getParentDirectory().getFileName().substring(0,8);
  Box b{x,y,w,47};if(b.contains(mouse))box(g,b,deck);
  icon(g,{x+6,y+14,18,18},waveIcon,mint);label(g,{x+36,y,w/3,47},title,15,white,true);
  label(g,{x+w/3+40,y,w/3,47},(oldProjects.count(f.getFullPathName())?String("0.4   /   "):String{})+f.getParentDirectory().getFileName(),14,quiet);
  label(g,{x+w-245,y,233,47},f.getLastModificationTime().formatted("%b %d, %Y    %H:%M"),14,quiet,false,Justification::centredRight);
  bind(b,f.getFullPathName(),[this,f]{openFile(f,shift);});++found;y+=48;rule(g,x,y,w,1);
 }
 if(!found)label(g,{x+4,y+11,w-10,28},filter.isEmpty()?"Saved sessions and recovery copies will appear here.":"No songs match the search.",15,quiet);
 label(g,{x,height-47,w-180,28},messageAt&&Time::getMillisecondCounterHiRes()-messageAt<8000?message:projects().getFullPathName(),13,quiet);
 button(g,{x+w-146,height-48,146,29},"Audio & MIDI",[this]{audioSettings();});
}
inline void Studio::paint(Graphics& g){
 hits.clear();width=getWidth();height=getHeight();g.fillAll(back);
 if(home){dashboard(g);return;}
 split=std::clamp(split,206,width/3);bottom=std::clamp(bottom,246,std::max(247,height-355));
 edgeX=showFiles?std::max(680,width-shelf.widthFor(width)):width;rowsBottom=height-26-(dock==hidden?38:bottom);
 px=(edgeX-split)*zoom/32.;
 scrollY=std::clamp(scrollY,0,std::max(0,rowTop((int)song.tracks.size())+scrollY-rowsBottom+28));
 header(g);arrangement(g);drawDock(g);
 box(g,{0,height-26,width,26},RGB(0xff171820));
 String msg=message;
 if(scanner)msg=scanner->status;
 else if(job)msg="Exporting  "+String(roundToInt(100*job->progress.load()))+"%   /   Click Export to cancel";
 else if(!engine.connected&&!verify&&Time::getMillisecondCounterHiRes()-messageAt>5000)msg="No output device. Open Audio & MIDI settings to connect.";
 else if(missingPlugins()&&Time::getMillisecondCounterHiRes()-messageAt>6500)msg="Offline plug-ins   /   Click here to repair. Working channels remain active.";
 else if(safeMode&&Time::getMillisecondCounterHiRes()-messageAt>6500)msg="Plug-ins suspended   /   Project menu to enable   /   MIDI export available";
 else if(Time::getMillisecondCounterHiRes()-messageAt>6500)msg=typing?"Typing keyboard on   /   A W S E D F T G Y H U J   /   Esc to exit":"Space   Play / stop       R   Record       X   Mixer       S   Split       Ctrl + wheel   Zoom";
 label(g,{16,height-26,width-400,26},msg,13,missingPlugins()?sun:quiet);
 if(missingPlugins())bind({0,height-26,width-400,26},"Repair plug-ins",[this]{repairMenu();},MouseCursor::PointingHandCursor);
 double rate=engine.hz.load();
 label(g,{width-390,height-26,373,26},(doc.dirty?(savedRev==doc.revision?"Recovery saved":"Unsaved"):"Ready")+String("      /      ")+number(rate/1000.,1)+" kHz     "+String(engine.lastSize.load())+" samples    "+String(engine.misses.load())+" late",13,dim,false,Justification::centredRight);
}
inline void Studio::header(Graphics& g){
 box(g,{0,0,width,61},panel);rule(g,0,60,width,1);
 mark(g,{12,12,36,36});bind({4,4,49,50},"Projects",[this]{if(discard()){doc.dirty=false;engine.send({Action::stop});closeNative(false);refreshFiles();showLibrary(false);home=true;}});
 tool(g,{54,14,30,32},menuIcon,"File and project menu",[this]{fileMenu();});
 label(g,{89,11,split-99,37},title(),17,white,true);bind({89,11,split-99,37},"File and project menu",[this]{fileMenu();});
 int x=split+4;
 tool(g,{x,14,30,32},backIcon,"Return to start   Home",[this]{seek(0);leftBeat=0;});
 tool(g,{x+33,14,30,32},stopIcon,"Stop and rewind",[this]{releaseKeys();starting=false;engine.send({Action::stop});engine.go(0);leftBeat=0;if(anchor>=0)anchor=0;});
 box(g,{x+68,12,42,36},mint,7);
 tool(g,{x+68,12,42,36},engine.running?(anchor>=0?stopIcon:pauseIcon):playIcon,anchor>=0?"Play / return to anchor   Space":"Play / pause   Space",[this]{playStop();},false,back);
 tool(g,{x+114,13,34,34},recIcon,"Record selected track   R",[this]{record();},recordRequest,red);
 tool(g,{x+151,13,34,34},loopIcon,"Cycle   /   Drag the main ruler to set range",[this]{
  if(right){
   auto a=input("Cycle start in beats from zero",number(song.loopA,2));if(a.isEmpty())return;
   auto b=input("Cycle end in beats from zero",number(song.loopB,2));if(b.isNotEmpty())edit("Cycle range",[&](Song& s){s.fixedCycle=true;s.loopA=a.getDoubleValue();s.loopB=b.getDoubleValue();});
  }else engine.loop=!engine.loop;
 },engine.loop,engine.loop?violet:quiet);
 tool(g,{x+188,13,34,34},clickIcon,"Metronome",[this]{engine.click=!engine.click;},engine.click,engine.click?mint:quiet);
 x+=235;
 double beats=engine.beat.load();auto here=song.atBeat(beats);double scale=4./here.den;int barNo=here.barAt(beats);double local=beats-here.startOf(barNo);
 auto two=[](int n){return String(n).paddedLeft('0',2);};
 auto value=String(1+barNo).paddedLeft('0',3)+"  "+two(1+int(local/scale)%here.num)+"  "+two(1+int(local/scale*4)%4);
 box(g,{x,9,122,42},back,6);
 label(g,{x+3,8,116,44},engine.count.load()>0?"Count  "+String(engine.count.load()):value,18,engine.count?red:mint,true,Justification::centred,true);
 bind({x,9,122,42},"Jump to bar",[this]{auto b=input("Go to bar",String(1+song.atBeat(engine.beat).barAt(engine.beat)));if(b.isNotEmpty()){auto beat=song.startOf(std::clamp(b.getIntValue(),1,100000)-1);seek(beat);leftBeat=beat;}});
 x+=132;
 button(g,{x,14,84,32},number(here.tempo,here.tempo==std::floor(here.tempo)?0:1)+" BPM",[this,here]{auto v=input("Tempo from bar "+String(here.measure+1),number(here.tempo,2));if(v.isNotEmpty())edit("Tempo changed",[&](Song& s){auto current=here;current.tempo=v.getDoubleValue();s.setSection(current);});});
 button(g,{x+90,14,48,32},String(here.num)+"/"+String(here.den),[this,here]{StringArray a{"3/4","4/4","5/4","6/8","7/8","9/8","12/8"};auto i=menu(a);if(i>=0)edit("Time signature",[&](Song& s){auto current=here;current.num=a[i].getIntValue();current.den=a[i].fromFirstOccurrenceOf("/",false,false).getIntValue();s.setSection(current);});});
 button(g,{x+144,14,65,32},keyNames[song.key]+(song.minor?" min":" maj"),[this]{changeKey();});
 if(width-x>465){auto* r=engine.newest;meter(g,{x+235,24,width-x-420,4},r?r->peakL.load():0);meter(g,{x+235,32,width-x-420,4},r?r->peakR.load():0);}
 tool(g,{width-163,14,30,32},gearIcon,"Audio and MIDI devices",[this]{audioSettings();});
 tool(g,{width-128,14,30,32},saveIcon,"Save song   Ctrl+S",[this]{save(false);});
 button(g,{width-90,14,76,32},job?"Cancel":"Export",[this]{bounceMenu();},true,violet);
 box(g,{0,61,width,40},deck);
 int addWidth=std::min(99,split-154);
 button(g,{10,68,addWidth,26},addWidth<77?"+ Add":"+  Add track",[this]{addTrack();});
 button(g,{15+addWidth,68,59,26},"Import",[this]{importFile();});
 button(g,{79+addWidth,68,67,26},"Anchor",[this]{setAnchor(anchor>=0?-1:engine.beat.load());},anchor>=0,mint,"Anchor / Space returns to the chosen ruler position");
 int a=split+3;
 tool(g,{a,67,28,28},undoIcon,"Undo   Ctrl+Z",[this]{undo(false);},false,doc.past.empty()?dim:white);
 tool(g,{a+32,67,28,28},redoIcon,"Redo   Ctrl+Shift+Z",[this]{undo(true);},false,doc.future.empty()?dim:white);
 magnet(g,{a+71,68,30,26},layoutSnap);
 button(g,{a+108,68,94,26},"Grid  "+gridName(grid),[this]{chooseGrid(grid);});
 button(g,{a+209,68,64,26},"Split",[this]{splitClip();},false,violet,"Split region at playhead   S");
 if(engine.monitor.load())button(g,{a+281,68,90,26},"Low latency",[this]{setMonitor(0);},true,mint,"Restore the full mix");
 else if(width-a>786)button(g,{a+281,68,90,26},"Duplicate",[this]{paste(true);},false,violet,"Duplicate selection   Ctrl+D");
 if(width-a>786)button(g,{a+383,68,105,26},scanner?"Cancel scan":"Scan plug-ins",[this]{scans();},scanner!=nullptr,sun);
 else if(!engine.monitor.load())button(g,{a+281,68,82,26},scanner?"Cancel":"Scan",[this]{scans();},scanner!=nullptr,sun);
 tool(g,{width-295,67,30,28},minusIcon,"Zoom out",[this]{zoom=std::max(.4,zoom/1.25);});
 button(g,{width-262,68,54,26},"Fit",[this]{zoom=std::clamp(32./song.length(),.08,24.);leftBeat=0;});
 tool(g,{width-205,67,30,28},plusIcon,"Zoom in",[this]{zoom=std::min(24.,zoom*1.25);});
 tool(g,{width-162,67,32,28},keyboardIcon,"Typing keyboard   K / Esc",[this]{releaseKeys();typing=!typing;if(typing)dock=instrument;},typing,typing?mint:quiet);
 tool(g,{width-120,67,32,28},mixIcon,"Mixer   X",[this]{dock=dock==mixer?hidden:mixer;},dock==mixer,dock==mixer?violet:quiet);
 button(g,{width-80,68,66,26},"Library",[this]{showLibrary(!showFiles);},showFiles);
}
inline void Studio::arrangement(Graphics& g){
 box(g,{0,101,edgeX,30},panel);rule(g,0,101,edgeX,1,back);
 label(g,{12,103,split-125,25},"Tracks  "+String(song.tracks.size()),13,quiet,true);
 button(g,{split-116,104,107,24},"Automation",[this]{automation=!automation;},automation,violet,"Show automation lanes   A");
 int hi=rowsBottom-131;
 Box field{split,101,edgeX-split,rowsBottom-101};
 {
  Graphics::ScopedSaveState crop(g);g.reduceClipRegion(field);
  if(choosingCycle)box(g,{beatX(std::min(cycleStart,cycleFinish)),101,std::abs(beatX(cycleFinish)-beatX(cycleStart)),30},mint.withAlpha(.28f),3);
  if(engine.loop)box(g,{beatX(song.loopA),102,beatX(song.loopB)-beatX(song.loopA),3},violet);
  int first=song.atBeat(leftBeat).barAt(leftBeat);
  int last=song.atBeat(xBeat(edgeX)).barAt(xBeat(edgeX));
  int skip=1;while((last-first)/skip>std::max(2,field.getWidth()/28))skip*=2;
  for(int m=first-first%skip;m<=last;m+=skip){
   double q=song.startOf(m);auto segment=song.atBeat(q);
   int x=beatX(q),w=beatX(song.startOf(m+skip))-x;
   if((m/skip)%2==0)box(g,{x,131,w,hi},RGB(0xff191a22));
   if(w>70&&skip==1)for(int j=1;j<segment.num;++j)rule(g,beatX(q+4.*j/segment.den),124,1,rowsBottom-124,RGB(0xff242631));
   rule(g,x,110,1,rowsBottom-110,edge);
   label(g,{x+7,106,48,21},String(m+1),13,quiet,true);
  }
  for(auto& timing:song.sections){
   int x=beatX(timing.at);if(x<split||x>=edgeX)continue;
   String tag=String(timing.measure+1)+"    "+number(timing.tempo,0)+"   "+String(timing.num)+"/"+String(timing.den);
   box(g,{x,105,98,24},violet,4);center(g,{x,105,98,24},tag,12,back,true);
   rule(g,x,129,1,hi+2,violet.withAlpha(.45f));
  }
 }
 bind({split,101,edgeX-split,30},"Seek or drag   /   Right-click for tempo, meter and cycle",[this]{
  if(right){
   auto beat=xBeat(mouse.x);auto current=song.atBeat(beat);auto measure=current.barAt(beat);
   auto barStart=song.startOf(measure);
   int command=menu({"Set tempo here...","Set time signature here...","Clear change at this bar","Cycle this bar","Anchor here",anchor>=0?"Clear anchor":"Enable anchor at playhead"});
   if(command<0)return;
   if(command==4){if(!recordRequest){setAnchor(snap(beat));seek(anchor);}return;}
   if(command==5){setAnchor(anchor>=0?-1:engine.beat.load());return;}
   if(command==3){edit("One bar cycle",[&](Song& s){s.fixedCycle=true;s.loopA=barStart;s.loopB=barStart+current.bar();});engine.loop=true;return;}
   current.measure=measure;
   if(command==0){auto v=input("Tempo from bar "+String(measure+1),number(current.tempo,2));if(v.isEmpty())return;current.tempo=v.getDoubleValue();}
   if(command==1){StringArray meters{"3/4","4/4","5/4","6/8","7/8","9/8","12/8"};int k=menu(meters);if(k<0)return;current.num=meters[k].getIntValue();current.den=meters[k].fromFirstOccurrenceOf("/",false,false).getIntValue();}
   edit("Updated tempo map",[&](Song& s){s.setSection(current,command==2);});return;
  }
  if(!engine.loop){seek(snap(xBeat(mouse.x)));drag=[this](int,int,bool){seek(snap(xBeat(mouse.x)));};return;}
  choosingCycle=true;cycleStart=cycleFinish=snap(xBeat(mouse.x));
  drag=[this](int,int,bool end){
   cycleFinish=snap(xBeat(std::clamp(mouse.x,split,edgeX)));
   if(!end)return;
   if(!moved||std::abs(cycleFinish-cycleStart)<.0625){seek(cycleStart);return;}
   edit("Set cycle range",[&](Song& s){s.fixedCycle=true;s.loopA=std::min(cycleStart,cycleFinish);s.loopB=std::max(cycleStart,cycleFinish);});
   engine.loop=true;checkAnchorCycle();
  };
 });
 Box gridArea{split,131,edgeX-split,hi};
 {Graphics::ScopedSaveState within(g);g.reduceClipRegion({0,131,edgeX,hi});
 int my=131-scrollY;
 if(my+masterH>131){
  box(g,{0,my,split,masterH-1},masterSelected?RGB(0xff304643):RGB(0xff232e32));rule(g,0,my,4,masterH-1,mint);
  label(g,{16,my+5,85,masterH-10},"Master",15,mint,true);
  auto open=[this]{masterSelected=true;fxIndex=0;scrollFX=0;dock=effects;};
  bind(Box{0,my,split,masterH}.getIntersection({0,131,split,hi}),"Master effects",open);
  button(g,{93,my+10,55,25},"FX  "+String(song.inserts.size()),open,masterSelected,mint);
  hits.back().area=hits.back().area.getIntersection({0,131,split,hi});
  gainBar(g,{155,my+24,split-166,19},0,mint);
  Graphics::ScopedSaveState s(g);g.reduceClipRegion(gridArea);
  box(g,{split,my,edgeX-split,masterH-1},mint.withAlpha(.045f));
  auto flag=[&](Section q){int x=beatX(q.at);rule(g,x,my,2,masterH-1,mint);label(g,{x+10,my+8,127,28},number(q.tempo,1)+" bpm   "+String(q.num)+"/"+String(q.den),12,mint,true);};
  flag(song.origin());for(auto q:song.sections)flag(q);
 }
 drawLane(g,0,my+masterH,mint);
 for(int index=0;index<(int)song.tracks.size();++index){
  auto& t=song.tracks[visualIndex(index)];int y=rowTop(index),h=rowH(t.id),id=t.id;
  if(y>=rowsBottom||rowTop(index+1)<=131)continue;
  bool active=(id==selected||trackSelection.count(id))&&!masterSelected;
  RGB tint(palette[t.colour]);
  box(g,{0,y,split,h},active?RGB(0xff343443):panel);
  if(active)box(g,{split,y,edgeX-split,h},tint.withAlpha(.055f));
  rule(g,0,y+h-1,edgeX,1,back.brighter(.08f));
  rule(g,0,y,4,h-1,tint);
  int dx=t.parent?12:0;
  auto header=Box{0,y,split,h}.getIntersection({0,131,split,hi});
  auto hit=[&](Box b){return b.getIntersection(header);};
  bind(header,t.name+"   /   Right-click for track settings",[=,this]{
   if(recordRequest&&selected!=id)return;
   dragIntoGroup=dock==instrument&&tr()&&tr()->sound==group&&selected!=id?selected:0;
   auto seed=trackSelection;int anchor=anchorTrack?anchorTrack:selected;
   bool grouped=seed.count(id)&&seed.size()>1;
   if(!grouped||shift||control||right)select(id,id==selected?focused:0);
   if(right){trackMenu();return;}if(twice){dock=tr()->sound==wave?detail:instrument;return;}
   if(shift&&anchor){anchorTrack=anchor;rangeSelect(anchor,index,control?seed:std::set<int>{});return;}
   if(control){
    if(!seed.erase(id))seed.insert(id);trackSelection=seed;regions.clear();
    for(auto& t:song.tracks)if(seed.count(t.id))for(auto& c:t.clips)regions.insert(c.id);
    return;
   }
   if(mouse.x<36){
    rangeDrag=true;rangeSelect(id,index,{});
    drag=[=,this](int,int,bool end){
     int dest=0;while(dest+1<(int)song.tracks.size()&&rowTop(dest+1)<=std::min(mouse.y,rowsBottom-1))++dest;
     rangeSelect(id,dest,{});rangeDrag=!end;
    };return;
   }
   trackDrag(id,index,grouped);
  },MouseCursor::DraggingHandCursor);
  if(folderHover==id)stroke(g,header,mint,3,2);
  center(g,{4,y,31+dx,h},trackNumber(t.id),t.parent?11:12,t.parent?quiet:dim,true);
  box(g,{36+dx,y+h/2-16,32,32},tint.withAlpha(.14f),7);
  icon(g,{43+dx,y+h/2-9,18,18},t.sound==wave?waveIcon:t.sound==group?folderIcon:t.sound>=kick&&t.sound<=hats||t.sound==kit?drumIcon:keyboardIcon,tint);
  int tx=78+dx;
  label(g,{tx,y+h/2-24,std::min(79,split-tx-54),22},t.name,14,white,true);
  for(int j=0;j<3;++j){
   Box b{tx+j*25,y+h/2+2,22,19};if(j==2&&t.sound==group)continue;
   bool on=j==0?t.mute:j==1?t.solo:selected==id&&armed;
   auto color=j==0?sun:j==1?mint:red;
   box(g,b,on?color:b.contains(mouse)?edge:back.brighter(.1f),4);
   center(g,b,StringArray{"M","S","R"}[j],12,on?back:j==2?red:quiet,true);
   bind(hit(b),StringArray{"Mute track","Solo track","Select and arm"}[j],[=,this]{
    if(j==2){if(recordRequest)return;bool old=selected==id&&armed;select(id);armed=!old;return;}
    edit(j?"Solo":"Mute",[&](Song& s){auto* t=s.track(id);auto& value=j?t->solo:t->mute;value=!value;});
   });
  }
  auto* strip=engine.newest->strip(id);
  int mx=tx+77;gainBar(g,{mx,y+h/2+1,split-mx-10,18},id,tint);
  meter(g,{mx,y+h/2+20,split-mx-10,3},strip&&strip->audible?strip->peak.load():0.f);
  bind(hit({0,y+h-4,split,6}),"Drag to resize track",[=,this]{drag=[=,this](int,int dy,bool){heights[id]=std::clamp(h+dy,52,200);};},MouseCursor::UpDownResizeCursor);
  drawLane(g,id,y+h,tint);
  Graphics::ScopedSaveState clip(g);g.reduceClipRegion(gridArea);
  auto lane=Box{split,y,edgeX-split,h-1}.getIntersection(gridArea);
  bind(lane,t.midi()?"Double-click for a new region":"Double-click to import audio",[=,this]{
   auto b=snap(xBeat(mouse.x));auto seed=control||shift?regions:std::set<int>{};select(id);seek(b);
   if(!right&&!twice){
    marquee=true;
    drag=[=,this](int,int,bool end){if(moved)selectBox(seed);marquee=!end;};
   }
   if(right||twice){if(tr()->midi())blankRegion(b);else if(tr()->sound==wave)importFile();else trackMenu();}
  });
  auto& displayed=clipDraft.contains(id)?clipDraft.at(id).clips:t.clips;
  for(auto& c:displayed){
   int x=beatX(c.at),w=std::max(2,beatX(c.end())-x-2);
   Box r{x+1,y+3,w,h-6};auto visible=r.getIntersection(gridArea);if(visible.isEmpty())continue;
   Graphics::ScopedSaveState cut(g);g.reduceClipRegion(visible);
   bool chosen=regions.count(c.id)>0;auto col=t.mute?tint.withMultipliedSaturation(.2f).withMultipliedBrightness(.58f):tint;
   box(g,r,back.interpolatedWith(col,chosen?.53f:.32f),5);
   box(g,r.withHeight(18),col.withMultipliedBrightness(chosen?1.f:.85f),4);
   box(g,{x+1,y+15,w,6},col.withMultipliedBrightness(chosen?1.f:.85f));
   label(g,{x+7,y+2,w-9,19},c.name,12.5,RGB(0xff161622),true);
   Box b=r.reduced(1,0).withTrimmedTop(20).withTrimmedBottom(3);
   if(c.audio){
    auto& a=*c.audio;
    if(!a.peaks.empty())for(int j=visible.getX();j<visible.getRight();++j){
     double u=double(j-r.getX())/w;
     int v=std::clamp(int((c.offset+(c.reverse?song.timeAt(c.end())-song.timeAt(c.at+u*c.len):song.timeAt(c.at+u*c.len)-song.timeAt(c.at)))*a.rate/128),0,int(a.peaks.size()-1));
     int n=std::max(1,roundToInt(b.getHeight()*.48*std::min(1.f,a.peaks[v]*c.gain)));
     rule(g,j,b.getCentreY()-n,1,2*n,col);
    }
   }else if(!c.notes.empty()){
    auto visibleNote=[&](Note& n){
     if(c.id==focused)n=movingNote(n,c);
     return c.audiblePart(n);
    };
    int lo=127,high=0;for(auto n:c.notes){if(!visibleNote(n))continue;lo=std::min(lo,n.pitch);high=std::max(high,n.pitch);}
    double range=std::max(5,high-lo+2);
    for(auto n:c.notes){
     if(!visibleNote(n))continue;
     int yp=roundToInt(b.getCentreY()+((high+lo)*.5-n.pitch)*(b.getHeight()-4)/range);
     int np=beatX(c.at+n.at)+2,nw=std::max(3,roundToInt(n.len*px)-2);
     box(g,{np,yp-1,nw,high==lo?4:2},col.brighter(.23f).withAlpha(.6f+n.vel*.4f),1);
    }
   }
   if(chosen)stroke(g,r,white.withAlpha(.94f),5,1.6f);
   int cid=c.id;
   auto beginDrag=[=,this](Gesture kind){
    dragIntoPad=padMode()&&kind==moveClips&&song.track(id)->sound==wave?selected:0;
    auto old=regions;select(id,cid,control||shift);if(dragIntoPad)dock=instrument;if(old.count(cid)&&!control&&!shift)regions=old;
    if(right){clipMenu();return;}if(twice){dock=region()&&region()->audio?detail:piano;return;}
    regionDrag(id,cid,kind);
   };
   bind(visible,c.name+" / Move region",[beginDrag]{beginDrag(moveClips);},MouseCursor::DraggingHandCursor);
   int handle=std::min(7,w/3);
   bind(r.withWidth(handle).getIntersection(gridArea),"Trim region start",[beginDrag]{beginDrag(trimStart);},MouseCursor::LeftRightResizeCursor);
   bind(r.withWidth(handle).withX(r.getRight()-handle).getIntersection(gridArea),"Trim region end",[beginDrag]{beginDrag(trimClip);},MouseCursor::LeftRightResizeCursor);
  }
  if(recordRequest&&id==selected&&engine.state==2){
   auto b=song.beatAt(engine.take.start,engine.hz.load());box(g,{beatX(b),y+2,std::max(2,beatX(engine.beat)-beatX(b)),h-4},red.withAlpha(.48f),4);
  }
 }
 if(marquee&&moved){
  auto area=Box::leftTopRightBottom(std::min(mouse.x,downAt.x),std::min(mouse.y,downAt.y),std::max(mouse.x,downAt.x)+1,std::max(mouse.y,downAt.y)+1).getIntersection(gridArea);
  box(g,area,violet.withAlpha(.16f));stroke(g,area,violet,1);
 }
 if(song.tracks.empty())center(g,gridArea.withTrimmedTop(masterH),"Add an instrument or drop an audio file here",18,quiet);
 }
 if(anchor>=0){
  int pin=beatX(anchor);
  if(pin>=split&&pin<edgeX){
   rule(g,pin,114,1,rowsBottom-114,mint.withAlpha(.62f));
   box(g,{std::max(split,pin-4),117,9,9},mint,2);
  }
 }
 if(dropLine>=131&&dropLine<rowsBottom)rule(g,0,dropLine-1,edgeX,2,mint);
 {
  Box bar{split,rowsBottom-14,edgeX-split,10};
  double max=maxLeft();int ww=std::clamp(roundToInt(bar.getWidth()*(1.-max/song.length())),28,bar.getWidth());
  int span=bar.getWidth()-ww;
  int origin=span&&max>0?roundToInt(span*std::clamp(leftBeat/max,0.,1.)):0;
  box(g,bar,back,4);box(g,{split+origin,bar.getY()+1,ww,8},bar.contains(mouse)?quiet:edge,4);
  if(span)bind(bar,"Scroll to the end of the last region",[=,this]{
   int offset=mouse.x-split-origin;if(offset<0||offset>ww)offset=ww/2;
   auto place=[=,this]{leftBeat=std::clamp((mouse.x-split-offset)*max/span,0.,max);};
   place();drag=[=](int,int,bool){place();};
  },MouseCursor::DraggingHandCursor);
 }
 int cur=beatX(engine.beat);
 if(cur>=split&&cur<edgeX){
  auto c=recordRequest?red:white;rule(g,cur,104,1,rowsBottom-104,c);
  Path p;p.addTriangle(cur-6.f,104,cur+6.f,104,float(cur),113);g.setColour(c);g.fillPath(p);
 }
 rule(g,split-1,101,1,rowsBottom-101,edge);
 bind({split-4,102,7,rowsBottom-102},"Drag to resize track list",[this]{drag=[this,a=split](int dx,int,bool){split=a+dx;};},MouseCursor::LeftRightResizeCursor);
 if(gesture==reorderTracks&&moved){
  for(int i=0;i<int(visualOrder.size());++i)if(trackSelection.count(song.tracks[visualIndex(i)].id)){
   int top=rowTop(i);if(top>=131&&top<rowsBottom)rule(g,0,top,edgeX,2,mint);
  }
 }
}
}
