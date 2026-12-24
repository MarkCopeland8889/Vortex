#pragma once
namespace va {
inline void Studio::openSpectrum(int channel,int slot){
 auto processor=std::dynamic_pointer_cast<SpectrumProcessor>(engine.newest->processorAt(channel,slot));
 require(bool(processor),"Insert unavailable");
 auto original=CurveFX::decode(processor->state());
 auto* t=original.key?song.track(original.key):nullptr;
 auto ui=make_unique<SpectrumWindow>(processor,original,t?t->name:"Self",[this]{playStop();});
 auto bounds=Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
 float zoom=std::min({1.f,(bounds.getWidth()-60.f)/ui->width,(bounds.getHeight()-90.f)/ui->height});
 ui->setSize(int(ui->width*zoom),int(ui->height*zoom));releaseKeys();
 int result=DialogWindow::showModalDialog(processor->title(),ui.get(),this,back,true,true,true);
 processor->publish(original);
 if(result==1&&ui->config.encode()!=original.encode()&&engine.newest->processorAt(channel,slot)==processor)
  edit("Applied "+processor->title(),[&](Song& s){
   for(auto& a:channel?s.track(channel)->inserts:s.inserts)if(a.id==slot)a.state=ui->config.encode();
  });
}
inline void Studio::pickDetector(int channel,int slot){
 StringArray names{"Self (internal)"};vector<int> ids{0};
 for(auto& t:song.tracks)if(t.id!=channel&&t.sound!=group){names.add(t.name);ids.push_back(t.id);}
 int n=menu(names);if(n<0)return;
 edit("Dynamics detector",[&](Song& s){
  for(auto& a:channel?s.track(channel)->inserts:s.inserts)if(a.id==slot){
   auto patch=CurveFX::decode(a.state);patch.key=ids[n];a.state=patch.encode();
  }
 });
}
inline void Studio::drawDock(Graphics& g){
 auto y=rowsBottom;Box bar{0,y,edgeX,38};box(g,bar,panel);rule(g,0,y,edgeX,1,edge);
 bind({0,y-3,edgeX,7},"Resize bottom panel",[this]{drag=[this,b=bottom](int,int dy,bool){bottom=std::clamp(b-dy,246,std::max(247,height-355));};},MouseCursor::UpDownResizeCursor);
 int x=12;StringArray names{"Piano roll","Instrument","Mixer","Inserts","Audio"};
 for(int i=0;i<5;++i){
  Box b{x,y+5,i<2?102:75,31};bool selectedDock=dock==i;
  if(b.contains(mouse))box(g,b,rail,4);
  center(g,b,names[i],14,selectedDock?violet:quiet,true);
  if(selectedDock)rule(g,b.getX()+6,y+35,b.getWidth()-12,2,violet);
  bind(b,names[i],[this,i]{dock=dock==i?hidden:(Dock)i;noteFocus=dock==piano;if(dock!=effects)masterSelected=false;});
  x+=b.getWidth()+3;
 }
 if(dock==piano||dock==instrument){
  drawPlayTools(g,{x+6,y+6,edgeX-x-51,26});
 }else if(edgeX>x+125){
  auto tag=masterSelected?String("Master"):tr()?tr()->name:String{};
  if(region()&&dock==piano)tag=region()->name;
  auto col=tr()&&!masterSelected?RGB(palette[tr()->colour]):mint;dot(g,x+25,y+20,4,col);
  int reserved=dock==mixer?224:0;
  if(dock==mixer)button(g,{edgeX-262,y+6,86,26},channelWidth==92?"Narrow":channelWidth==76?"Slim":"Wide",[this]{
   auto i=menu({"Slim","Narrow","Wide"});if(i>=0)channelWidth=std::array<int,3>{76,92,136}[i];
  });
  label(g,{x+37,y+4,edgeX-x-84-reserved,31},tag,14,col,true);
  if(dock==mixer)button(g,{edgeX-170,y+6,115,26},detached&&detached->isVisible()?"Close window":"Pop out mixer",[this]{popMixer();});
 }
 tool(g,{edgeX-40,y+6,30,26},dock==hidden?plusIcon:downIcon,"Toggle editor",[this]{dock=dock==hidden?piano:hidden;});
 if(dock==hidden)return;
 Box content{0,y+38,edgeX,height-y-64};box(g,content,RGB(0xff191a21));
 Graphics::ScopedSaveState clip(g);g.reduceClipRegion(content);
 if(dock==mixer){drawMixer(g,content);return;}
 if(!tr()&&!masterSelected){center(g,content,"Select a track to edit",17,quiet);return;}
 if(dragIntoGroup&&gesture==reorderTracks){groupPanel(g,content,dragIntoGroup);return;}
 if(dragIntoPad&&clipGesture()){drawPads(g,content);return;}
 if(dock==effects)drawFX(g,content);else if(dock==piano)drawRoll(g,content);else if(dock==instrument)drawSynth(g,content);else drawAudio(g,content);
}
inline void Studio::drawRoll(Graphics& g,Box b){
 if(!tr()||!tr()->midi()){center(g,b,"Choose an instrument track to edit notes",16,quiet);return;}
 performanceRow(g,b.withY(b.getY()+34));
 if(!region()){b.removeFromTop(64);button(g,b.withSizeKeepingCentre(209,34),"Create a MIDI region",[this]{blankRegion(engine.beat);},true);return;}
 auto& c=*region();auto col=RGB(palette[tr()->colour]);
 int top=b.getY()+4;
 button(g,{9,top,26,25},"-",[this]{changeOctave(octave-1);},false,violet,"Octave down");
 button(g,{38,top,72,25},"Oct  C"+String(octave),[this]{int i=menu({"C0","C1","C2","C3","C4","C5","C6","C7","C8"},octave);if(i>=0)changeOctave(i);});
 button(g,{113,top,26,25},"+",[this]{changeOctave(octave+1);},false,violet,"Octave up");
 magnet(g,{151,top,28,25},rollSnap);
 button(g,{183,top,85,25},"Grid "+gridName(rollGrid),[this]{chooseGrid(rollGrid);});
 button(g,{282,top,94,25},"Quantize Q",[this]{quantize();},true,violet,"Apply quantization");
 button(g,{380,top,80,25},gridName(quantGrid)+"  "+String::charToString(0x25be),[this]{chooseGrid(quantGrid);},false,violet,"Quantize resolution");
 button(g,{464,top,80,25},number(quantStrength*100,0)+"%   ...",[this]{quantOptions();},false,violet,"Strength, swing, starts, ends and scope");
 if(edgeX>=913||(edgeX>=758&&edgeX<825))button(g,{671,top,82,25},"Legato",[this]{legato();},false,mint,"Join selected notes or all notes in this region");
 if(edgeX>=825&&edgeX<913)button(g,{557,top,108,25},"Notes / Legato",[this]{int i=menu({"Legato","Transpose"});if(i==0)legato();if(i==1){auto v=input("Semitones","0");if(v.isNotEmpty())transpose(v.getIntValue(),notes.empty());}});
 if(edgeX>=913)button(g,{557,top,108,25},"Transpose notes",[this]{
  int i=notes.empty()?0:menu({"Entire region","Selected notes"});if(i<0)return;
  auto value=input("Transpose by semitones","0");if(value.isNotEmpty())transpose(value.getIntValue(),i==0);
 });
 if(edgeX<825){top=b.getY()+4;}
 if(edgeX<825){
  button(g,{557,top,108,25},"Notes / zoom",[this]{
   int n=menu({"Transpose notes","Zoom in","Zoom out","Fit","Legato"});if(n==4)legato();
   if(!n){auto v=input("Transpose by semitones","0");if(v.isNotEmpty())transpose(v.getIntValue(),notes.empty());}
   if(n==1||n==2)zoomRoll((edgeX+74)/2,n==1?1.5:.67);if(n==3)fitRoll();
  });
 }else{
  button(g,{edgeX-148,top,29,25},"-",[this]{zoomRoll((edgeX+74)/2,.67);},false,violet,"Zoom out piano roll");
  auto [left,right]=c.noteExtent();bool tails=left<0||right>c.len+1.e-8;
  button(g,{edgeX-115,top,69,25},"Fit",[this]{fitRoll();},tails,mint,"Fit every note, including muted parts past the clip edges");
  button(g,{edgeX-42,top,29,25},"+",[this]{zoomRoll((edgeX+74)/2,1.5);});
 }
 if(edgeX>1150)label(g,{761,top,edgeX-918,25},(quantAll||notes.empty()?"All notes":String(notes.size())+" selected")+String("   /   ")+StringArray{"Starts","Ends","Starts + ends"}[quantMode]+"   /   Swing "+number(50+quantSwing*50,0)+"%",12,quiet);
 b.removeFromTop(64);auto ruler=b.removeFromTop(20);
 int y=b.getY(),h=14,keyW=74;int rows=b.getHeight()/h;
 auto field=b.withTrimmedLeft(keyW);double step=field.getWidth()*rollZoom/c.len;
 double origin=rollLeft;
 auto xp=[=](double a){return keyW+roundToInt(std::clamp(step*(a-origin),-1.e8,1.e8));};
 box(g,ruler,deck);center(g,ruler.withWidth(keyW),"Beat",12,quiet,true);
 auto seekRuler=[=,this,offset=c.at]{seek(std::max(0.,offset+origin+(mouse.x-keyW)/step));};
 bind(ruler.withTrimmedLeft(keyW),"Seek in this MIDI region",[this,seekRuler]{seekRuler();drag=[seekRuler](int,int,bool){seekRuler();};},MouseCursor::PointingHandCursor);
 {
  Graphics::ScopedSaveState scope(g);g.reduceClipRegion(ruler.withTrimmedLeft(keyW));
  auto from=std::max(0.,c.at+origin),to=std::min(100000.,from+field.getWidth()/step);
  int first=song.atBeat(from).barAt(from),last=song.atBeat(to).barAt(to),skip=1;
  while((last-first)/skip>field.getWidth()/30)skip*=2;
  for(int m=first;m<=last;m+=skip){
   auto beat=song.startOf(m);auto meter=song.atBeat(beat+.00001);
   for(int i=0;i<meter.num;++i){
    int x=xp(beat+i*4./meter.den-c.at);
    if(i&&(skip!=1||step*4/meter.den<26))break;
    rule(g,x,ruler.getY()+3,1,15,edge);
    label(g,{x+4,ruler.getY(),48,19},i?String(i+1):String(m+1),12,i?dim:white,!i);
   }
  }
  rule(g,xp(engine.beat-c.at),ruler.getY(),2,20,mint);
 }
 keyTop=std::clamp(keyTop,rows-1,127);
 for(int i=0;i<=rows&&keyTop>=i;++i){
  int pitch=keyTop-i;bool black=MidiMessage::isMidiNoteBlack(pitch);
  int ty=y+h*i;Box key{0,ty,keyW-2,h-1};box(g,key,engine.keyLit(pitch)?col:black?RGB(0xff333542):RGB(0xffa6abbd));
  if(pitch%12==0||key.contains(mouse))label(g,key.withTrimmedLeft(7),noteName(pitch),12,black?white:back,true);
  box(g,{keyW,ty,field.getWidth(),h-1},black?RGB(0xff1b1c24):RGB(0xff21232e));
  if(pitch%12==0)rule(g,keyW,ty+h-1,field.getWidth(),1,edge);
  bind(key.getIntersection(b),"Audition "+noteName(pitch),[this,pitch]{press(pitch);drag=[this,pitch](int,int,bool end){if(end)release(pitch);};});
 }
 auto rectFor=[&](const Note& n){
  int x=xp(n.at);return Box{x,y+(keyTop-n.pitch)*h+1,std::max(3,xp(n.at+n.len)-x-1),h-2};
 };
 auto visibleEnd=std::min(c.len,origin+c.len/rollZoom);
 Graphics::ScopedSaveState clip(g);g.reduceClipRegion(field);
 auto at=c.at+std::max(0.,origin);
 auto section=song.atBeat(at);
 int bar=section.barAt(at);auto last=song.atBeat(c.at+visibleEnd).barAt(c.at+visibleEnd);
 int skip=1;while((last-bar)/skip>field.getWidth()/6)skip*=2;
 for(int i=bar;i<=last;i+=skip){
  double begin=song.startOf(i)-c.at,end=song.startOf(i+1)-c.at;
  rule(g,xp(begin),y,1,b.getHeight(),dim);
  if(rollGrid>0&&skip==1){
   double div=rollGrid;while(step*div<6)div*=2;
   double anchor=song.atBeat(c.at+begin+.0000001).at-c.at;
   for(double n=anchor+std::ceil((std::max(origin,begin)-anchor)/div-1.e-8)*div;n<std::min(end,visibleEnd)-1.e-8;n+=div){
    if(std::abs(n-begin)<1.e-8)continue;
    bool beat=std::abs(std::round(n-begin)-(n-begin))<.0001;
    rule(g,xp(n),y,1,b.getHeight(),beat?edge:RGB(0xff2c2d37));
   }
  }
 }
 auto clipX=xp(0.),clipEnd=xp(c.len);
 auto inside=field.getIntersection({clipX,y,clipEnd-clipX,field.getHeight()});
 if(clipX>keyW){box(g,field.withRight(std::min(clipX,field.getRight())),back.withAlpha(.7f));rule(g,clipX,y,1,field.getHeight(),quiet);}
 if(clipEnd<field.getRight()){box(g,field.withLeft(std::max(clipEnd,keyW)),back.withAlpha(.7f));rule(g,clipEnd,y,1,field.getHeight(),quiet);}
 bind(field,editTool?"Draw a note / Drag to set length":"Select notes / Drag a box",[=,this,len=c.len]{
  noteFocus=true;int pitch=std::clamp(keyTop-(mouse.y-y)/h,0,127);
  auto at=noteSnap(origin+(mouse.x-keyW)/step,std::max(0.,len-.00001));
  if(!editTool){
   if(right)return;
   gesture=lasso;
   drag=[=,this](int,int,bool end){
    if(!end||!region())return;
    if(!control&&!shift)notes.clear();
    auto area=Box::leftTopRightBottom(std::min(mouse.x,downAt.x),std::min(mouse.y,downAt.y),std::max(mouse.x,downAt.x)+1,std::max(mouse.y,downAt.y)+1);
    for(auto& n:region()->notes)if(Box{xp(n.at),y+(keyTop-n.pitch)*h,std::max(2,xp(n.at+n.len)-xp(n.at)),h}.intersects(area))notes.insert(n.id);
   };return;
  }
  if(right){if(copiedNotes.size())paste();return;}
  if(!inside.contains(mouse)||at>=len-.000001)return;
  double unit=rollGrid<0?song.atBeat(region()->at+at).bar():rollGrid;
  gesture=drawNote;pencil={pitch,at,std::min(unit,len-at)};
  audition(pitch);
  drag=[=,this](int dx,int,bool end){
   if(!end||!region())return;audition(-1);
   auto note=dx<3?pencil:dragResult(pencil,*region(),drawNote,dx/step,0);
   int id=0;timingEdit("Added "+noteName(pitch),[&](Song& s){
    auto& dst=*s.track(selected)->clip(focused);s.note(dst,pitch,note.at,note.len,engine.velocity(.8f));id=dst.notes.back().id;
   });notes={id};
  };
 },editTool?MouseCursor::CrosshairCursor:MouseCursor::NormalCursor);
 auto draw=[&](const Note& n,bool selected,bool preview){
  auto rect=rectFor(n);auto ink=preview?mint:selected?white:col.withMultipliedBrightness(.6f+n.vel*.4f);
  if(!rect.intersects(field))return;
  if(n.at<0||n.at+n.len>c.len+1.e-8){
   box(g,rect,ink.withAlpha(.25f),2);
   if(n.at<0&&n.at+n.len>0)rule(g,clipX,rect.getY(),2,rect.getHeight(),white);
   if(n.at<c.len&&n.at+n.len>c.len)rule(g,clipEnd-2,rect.getY(),2,rect.getHeight(),white);
  }
  auto body=rect.getIntersection(inside);
  {
   Graphics::ScopedSaveState mask(g);g.reduceClipRegion(inside);box(g,rect,ink,2);
   if(body.getWidth()>37)label(g,body.reduced(4,0),noteName(n.pitch),11,back,true);
  }
  if(preview){
   rule(g,rect.getX(),y,1,b.getHeight(),mint.withAlpha(.55f));stroke(g,rect,white.withAlpha(.75f),2);
  }
 };
 bool adjusting=gesture==moveNotes||gesture==trimLeft||gesture==trimRight;
 for(auto& n:c.notes){
  auto full=rectFor(n),rect=full.getIntersection(field);if(rect.isEmpty())continue;
  bool on=notes.count(n.id);
  if(on&&adjusting&&moved)continue;
  draw(n,on,false);
  int handle=std::min(7,full.getWidth()/3);
  auto start=[=,this,id=n.id,pitch=n.pitch,anchor=n](Gesture kind){
   noteFocus=true;
   if(!control&&!shift&&!notes.count(id))notes.clear();
   if(!right&&(control||shift)&&notes.count(id)){notes.erase(id);return;}else notes.insert(id);
   if(right&&!shift){erase();return;}
   if(right){
    int i=menu({"Delete","Velocity","Duplicate","Copy","Quantize","Transpose..."});
    if(i==0)erase();if(i==2)paste(true);if(i==3)copy();if(i==4)quantize();
    if(i==5){auto st=input("Transpose selected notes by semitones","0");if(st.isNotEmpty())transpose(st.getIntValue(),false);}
    if(i==1){auto value=input("Velocity 1 to 127","100");if(value.isNotEmpty())timingEdit("Note velocity",[&](Song& s){for(auto& note:s.track(selected)->clip(focused)->notes)if(notes.count(note.id))note.vel=std::clamp(value.getIntValue(),1,127)/127.f;});}return;
   }
   if(twice){erase();return;}
   if(kind==velocityEdit){
    gesture=kind;dragShape=MouseCursor::UpDownResizeCursor;
    if(!engine.running)audition(pitch);
    drag=[=,this](int,int dy,bool end){
     int v=std::clamp(roundToInt(anchor.vel*127)-dy,1,127);
     if(!end){say("Velocity   "+String(v));return;}
     if(moved&&dy)timingEdit("Adjusted velocity",[&](Song& s){
      for(auto& note:s.track(selected)->clip(focused)->notes)if(notes.count(note.id))
       note.vel=std::clamp(roundToInt(note.vel*127)-dy,1,127)/127.f;
     });
    };return;
   }
   gesture=kind;
   if(!engine.running)audition(pitch);
   drag=[=,this](int dx,int dy,bool end){
    int semis=-roundToInt(double(dy)/h);
    updateMotion(anchor,dx/step,semis,end);
    if(!end)return;
    audition(-1);if(!moved||!region())return;
    timingEdit(kind==moveNotes?"Moved notes":"Changed length",[&](Song& s){
     auto& dst=*s.track(selected)->clip(focused);
     for(auto& note:dst.notes)if(notes.count(note.id))note=movingNote(note,dst);
    });
   };
  };
  if(editTool)bind(rect,"Drag vertically for velocity / Right-click deletes",[start]{start(velocityEdit);},MouseCursor::UpDownResizeCursor);
  else bind(rect,"Move note / Right-click deletes",[start]{start(moveNotes);},MouseCursor::DraggingHandCursor);
  if(editTool&&handle>=1){
   bind(full.withWidth(handle).getIntersection(field),"Trim note start",[start]{start(trimLeft);},MouseCursor::LeftRightResizeCursor);
   bind(full.withTrimmedLeft(full.getWidth()-handle).getIntersection(field),"Trim note end",[start]{start(trimRight);},MouseCursor::LeftRightResizeCursor);
  }
 }
 if(drag&&moved){
  if(gesture==lasso)stroke(g,Box::leftTopRightBottom(std::min(mouse.x,downAt.x),std::min(mouse.y,downAt.y),std::max(mouse.x,downAt.x),std::max(mouse.y,downAt.y)),white);
  if(gesture==drawNote)draw(mouse.x-downAt.x<3?pencil:dragResult(pencil,c,drawNote,(mouse.x-downAt.x)/step,0),true,true);
  if(adjusting)for(auto& n:c.notes)if(notes.count(n.id))
   draw(movingNote(n,c),true,true);
 }
 double play=engine.beat-c.at;if(play>=origin&&play<visibleEnd)rule(g,xp(play),y,1,b.getHeight(),white);
}
inline void Studio::pickBank(bool add){
 releaseKeys();
 auto soundsList=soundChoices();require(!soundsList.empty(),"No sounds in the Sounds folder");
 std::map<String,std::map<String,PopupMenu>> pages;PopupMenu choices;
 choices.addItem(1000000,"Find a sound...");choices.addSeparator();
 for(int i=0;i<int(soundsList.size());++i){
  auto& opt=soundsList[i];
  auto source=opt.path.endsWith("sf2")?opt.path.dropLastCharacters(4):opt.family=="Salamander"?String("Salamander drums"):
    opt.name.contains("PERF")?String("Virtual Playing Orchestra / Performance"):String("Virtual Playing Orchestra / Standard");
  pages[source][opt.family].addItem(i+1,opt.name,true,!add&&tr()&&tr()->soundFile==opt.path&&tr()->program==opt.program);
 }
 for(auto& [title,groups]:pages){
  PopupMenu section;for(auto& [name,list]:groups)section.addSubMenu(name,list);choices.addSubMenu(title,section);
 }
 int i=choices.show();if(!i)return;
 if(i==1000000){
  auto term=input("Find by instrument, bank or family",{});if(term.isEmpty())return;
  StringArray found;vector<int> indices;
  for(int k=0;k<int(soundsList.size());++k){
   auto& opt=soundsList[k];auto title=opt.name+"  /  "+opt.family;
   if(opt.path.endsWith("sf2"))title+="  /  "+opt.path.dropLastCharacters(4);
   if(title.containsIgnoreCase(term)){found.add(title);indices.push_back(k+1);}
  }
  require(!found.isEmpty(),"No matching sound");int j=menu(found);if(j<0)return;i=indices[j];
 }
 applySound(soundsList[i-1],add);
}
inline void Studio::applySound(SoundChoice opt,bool add){
 require(add||(tr()&&tr()->midi()&&!masterSelected),"Select an instrument track to replace its sound");
 releaseKeys();int id=selected;
 edit("Loaded "+opt.name,[&](Song& s){
  auto& t=add?s.add(bankSound,opt.name):*s.track(id);id=t.id;t.preset(bankSound);
  t.unpitched=opt.family=="Drum kits"||opt.family=="Salamander";t.program=opt.program;t.soundFile=opt.path;t.patchName=opt.name;
 });
 if(add){select(id);ensureTrack();}
 if(opt.family=="Drum kits"||opt.family=="Salamander")changeOctave(2);
 else if(opt.name.containsIgnoreCase("bass"))changeOctave(3);
 else changeOctave(4);
 dock=instrument;
}
inline void Studio::chooseSound(){
 if(!tr())return;
 if(tr()->sound==external){pluginWindow();return;}
 PopupMenu choose;choose.addItem(1+singularity,sounds[singularity]);choose.addSeparator();
 for(int i=keys;i<=lead;++i){
  PopupMenu sub;sub.addItem(i+1,sounds[i]);
  int n=0;for(auto& patch:patches){if(patch.kind==i)sub.addItem(100+n,patch.name,true,tr()->patchName==patch.name);++n;}
  choose.addSubMenu(StringArray{"Keys","Bass","Pads","Plucks","Leads"}[i],sub);
 }
 PopupMenu drums;for(int i:{kick,snare,hats,kit})drums.addItem(i+1,sounds[i]);choose.addSubMenu("Drums",drums);
 choose.addSeparator();choose.addItem(453,"Sound library...");choose.addItem(450,"Find a preset...");
 choose.addItem(451,"Save sound as...");choose.addItem(452,"Load saved sound...");
 int code=choose.show();if(!code)return;
 if(code==450){
  String term=input("Find preset",{});if(term.isEmpty())return;StringArray found;vector<int> matches;int i=0;
  for(auto& p:patches){if((String(p.name)+" "+sounds[p.kind]).containsIgnoreCase(term)){found.add(p.name);matches.push_back(i);}++i;}
  require(!found.isEmpty(),"No matching preset");int k=menu(found);if(k<0)return;code=100+matches[k];
 }
 if(code==453){pickBank(false);return;}
 if(code>=451){
  auto dir=dataRoot().getChildFile("Sounds");dir.createDirectory();
  if(code==451){
   auto title=input("Save sound",tr()->patchName.isEmpty()?tr()->name:tr()->patchName);if(title.isEmpty())return;
   Song snapshot;snapshot.name=title;auto& voice=snapshot.add(keys);voice=*tr();voice.clips.clear();voice.curve.clear();voice.lanes.lanes.clear();voice.inserts.clear();
   voice.id=1;voice.parent=voice.side=voice.sendBus=0;voice.patchName=title;
   SessionIO::write(dir.getNonexistentChildFile(File::createLegalFileName(title),".vtxsound"),snapshot);say("Saved "+title);return;
  }
  FileChooser fc("Open a Vortex sound",dir,"*.vtxsound");if(!fc.browseForFileToOpen())return;
  auto model=SessionIO::read(fc.getResult());require(model.tracks.size()==1&&model.tracks.front().midi()&&model.tracks.front().sound!=external,"Select a native sound");
  auto patch=model.tracks.front();
  edit("Loaded "+model.name,[&](Song& s){
   auto& t=*s.track(selected);auto old=t;
   t=patch;t.id=old.id;t.name=old.name;t.parent=old.parent;t.colour=old.colour;t.clips=old.clips;t.inserts=old.inserts;t.curve=old.curve;
   t.lanes=old.lanes;t.mute=old.mute;t.solo=old.solo;t.pan=old.pan;t.db=old.db;t.ghost=old.ghost;t.trim=old.trim;t.polarity=old.polarity;
   t.side=old.side;t.relMs=old.relMs;t.keyGain=old.keyGain;t.postKey=old.postKey;t.sendBus=old.sendBus;t.sendDb=old.sendDb;t.sendPan=old.sendPan;t.preSend=old.preSend;
  });return;
 }
 edit("Changed sound",[&](Song& s){auto* t=s.track(selected);t->sample.reset();if(code>=100)t->loadPatch(patches[code-100]);else t->preset(code-1);});
}
inline void Studio::drawSynth(Graphics& g,Box b){
 if(tr()&&tr()->sound==group){groupPanel(g,b,selected);return;}
 if(!tr()||!tr()->midi()){center(g,b,"Select an instrument, or choose Add track",16,quiet);return;}
 if(tr()->sound==kit){drawPads(g,b);return;}
 auto& t=*tr();auto color=RGB(palette[t.colour]);int y=b.getY()+11;
 int w=std::min(205,(edgeX-64)/5);int kh=std::clamp(b.getHeight()-221,48,100);int ky=b.getBottom()-kh-10;
 button(g,{17,y,w,29},t.sound==external?pluginName(t.instrument):t.patchName.isEmpty()?sounds[t.sound]:t.patchName,[this]{chooseSound();},true,color);
 int hx=28+w;
 button(g,{hx,y,98,29},typing?"Typing on":"Typing off",[this]{releaseKeys();typing=!typing;},typing,mint);
 button(g,{hx+105,y,88,29},"Oct  "+String(octave),[this]{int i=menu({"0","1","2","3","4","5","6","7","8"},octave);if(i>=0){releaseKeys();octave=i;}});
 button(g,{hx+200,y,104,29},voicingName(voicing),[this]{
  StringArray menuItems;for(int n=0;n<=maxRows;++n)menuItems.add(voicingName(n));
  int i=menu(menuItems,voicing);if(i>=0){releaseKeys();voicing=i;padX=padY=-1;gridSize=std::max(gridSize,voicing);syncPlay(true);}
 },voicing>0);
 button(g,{hx+311,y,100,29},arp?"Sync   1/"+String(arp):"Arp off",[this]{arpOptions();},arp!=0,mint,"Tempo-synced arpeggiator");
 if(t.sound<kick)button(g,{hx+419,y,std::min(138,edgeX-hx-425),29},StringArray{"Shape","Oscillators","Filter","Envelope"}[synthPage],[this]{int i=menu({"Shape","Oscillators","Filter","Envelope"},synthPage);if(i>=0)synthPage=i;});
 if(edgeX>hx+686)button(g,{hx+571,y,106,29},"Advanced",[this]{popGenerator(1);},song.generator.advanced);
 if(edgeX>hx+785)button(g,{hx+683,y,92,29},"Presets",[this]{presets(0);});
 if(edgeX>hx+900)button(g,{hx+781,y,108,29},"Reset to T1",[this]{resetTimes();});
 y+=40;int cw=(edgeX-450)/3;
 if(t.sound==singularity){
  button(g,{17,y,206,30},"VORTEX Singularity",[this]{openSignature();},true,mint);
  button(g,{233,y,206,30},t.patchName,[this]{
   StringArray choices;for(auto& sound:signatureSounds())choices.add(sound.name);
   int n=menu(choices);if(n>=0)edit("Singularity preset",[&](Song& s){s.track(selected)->setSignature(signatureSounds()[n]);});
  });
  label(g,{452,y,edgeX-470,30},"Open the editor or choose a sound",14,quiet);
 }else if(t.sound==bankSound){
  button(g,{17,y,177,30},"Browse sounds",[this]{pickBank(false);},true,color);
  label(g,{207,y,edgeX-510,30},t.soundFile,14,quiet);
 }else if(t.sound==external){
  bool missing=unavailable(t.id);
  button(g,{17,y,176,30},safeMode?"Enable plug-ins":missing?"Repair plug-ins...":"Open native editor",[this]{pluginWindow();},missing,sun);
  int room=edgeX-510;
  if(missing)label(g,{207,y,room,30},"Offline   /   Saved patch retained",14,sun);
  else if(!safeMode&&room>128)button(g,{207,y,128,30},"Reload audio",[this]{enablePlugins(true);},false,violet,"Recreate processors and restore the full mix");
 }
 else{
  auto param=[&](int i,String n,float Track::*key,float low,float high){
   int row=i/3;int ty=y+row*42;if(ty+33>ky)return;
   slider(g,{19+i%3*cw,ty,cw-22,34},n,t.*key,low,high,"",[this,key,n,id=selected](float v){adjustParam(id,key,v,true,n);},color,{},[this,key,id=selected](float v){adjustParam(id,key,v,false,{});});
  };
  if(t.sound<kick&&synthPage==1){
   StringArray choices{"Factory","Sine","Triangle","Saw","Square","Pulse"};
   for(int k=0;k<2;++k)button(g,{17+k*cw,y,cw-19,29},String(k?"B   ":"A   ")+choices[k?t.oscB:t.oscA],[this,k,choices]{
    int n=menu(choices,k?tr()->oscB:tr()->oscA);if(n>=0)edit("Oscillator",[&](Song& s){auto& t=*s.track(selected);(k?t.oscB:t.oscA)=n;});
   });
   button(g,{17+2*cw,y,cw-19,29},"B    "+String(t.interval)+" st",[this]{String v=input("Oscillator B semitones",String(tr()->interval));if(v.isNotEmpty())edit("Interval",[&](Song& s){s.track(selected)->interval=v.getIntValue();});});
   param(3,"Width",&Track::width,.05f,.95f);param(4,"Detune",&Track::detune,0,2);param(5,"Noise",&Track::noise,0,.5f);
  }else if(t.sound<kick&&synthPage==2){
   StringArray modes{"Low pass","Band pass","High pass"};button(g,{17,y,cw-19,29},modes[t.mode],[this,modes]{auto n=menu(modes,tr()->mode);if(n>=0)edit("Filter type",[&](Song& s){s.track(selected)->mode=n;});});
   param(1,"Cutoff",&Track::tone,0,1);param(2,"Resonance",&Track::resonance,0,1);
   param(3,"Drive",&Track::drive,0,1);param(4,"Envelope",&Track::env,-1,1);param(5,"LFO   /   4 beats",&Track::wobble,0,.48f);
  }else if(t.sound<kick&&synthPage==3){
   param(0,"Attack",&Track::attack,0,4);param(1,"Decay",&Track::decay,0,4);param(2,"Sustain",&Track::sustain,0,1);
   param(3,"Release",&Track::release,0,8);param(4,"Filter depth",&Track::env,-1,1);
  }else{
  if(t.sound==sampler)button(g,{17,y,cw-22,30},"Root  "+noteName(t.root),[this]{auto v=input("Root MIDI note",String(tr()->root));if(v.isNotEmpty())edit("Root note",[&](Song& s){s.track(selected)->root=v.getIntValue();});});
  else param(0,"Tone",&Track::tone,0,1);
  if(t.sound<kick||t.sound==sampler){
   param(1,"Attack",&Track::attack,0,2);param(2,"Release",&Track::release,0,3);
   if(t.sound!=sampler){param(3,"Blend",&Track::blend,0,1);param(4,"Detune",&Track::detune,0,.55f);param(5,"Sub",&Track::sub,0,1);}
  }
  }
  if(t.sound>=kick&&t.sound<=hats||t.sound==kit)label(g,{cw+25,y,cw*2-36,32},t.sound==kit?"C2   Kick       D2   Snare       F#2   Hats":"One-shot percussion",14,quiet);
 }
 for(int k=2;k<=3;++k){
  int x=edgeX-417+(k-2)*63;
  auto rate=k==2?arp:song.generator.strum;
  button(g,{x,y,58,23},rate?"1/"+String(rate):presetType(k),[this,k]{toggleGenerator(k);},rate>0,k==2?mint:violet);
  int h=ky-y-57;if(h>=18)speedBar(g,{x,y+26,58,h},k,true);
  button(g,{x,ky-28,58,22},presetType(k)+" >",[this,k]{popGenerator(k);},false,violet,presetType(k)+" Order");
 }
 drawPerformance(g,edgeX-219,y,ky);
 int base=(octave+1)*12;int whites=std::min(35,(128-base)/12*7+5);
 double keyw=(edgeX-34.)/whites;
 for(int black=0;black<2;++black){
  int idx=0;
  for(int n=base;n<128&&idx<whites;++n){
   bool dark=MidiMessage::isMidiNoteBlack(n);int x=17+roundToInt(idx*keyw);if(!dark)++idx;
   if(dark!=bool(black))continue;
   Box k=dark?Box{x-roundToInt(keyw*.31),ky,roundToInt(keyw*.62),roundToInt(kh*.61)}:Box{x,ky,roundToInt(idx*keyw)+17-x-1,kh};
   auto fg=dark?white:panel;box(g,k,engine.keyLit(n)?color:dark?RGB(0xff111218):RGB(0xffd2d4df),3);
   if(typing&&n-base<typingKeys().length())center(g,k.withTrimmedTop(k.getHeight()-18),String::charToString(typingKeys()[n-base]),12,fg,true);
   else if(n%12==0)center(g,k.withTrimmedTop(k.getHeight()-19),noteName(n),12,fg,true);
   bind(k,noteName(n),[this,n]{press(n);drag=[this,n](int,int,bool end){if(end)release(n);};});
  }
 }
}
inline void Studio::drawMixer(Graphics& g,Box b){
 int w=channelWidth;
 int maxScroll=std::max(0,w*(int)song.tracks.size()-edgeX+130);mixX=std::clamp(mixX,0,maxScroll);
 int y=b.getY(),low=b.getBottom();
 for(int i=0;i<=(int)song.tracks.size();++i){
  bool out=i==song.tracks.size();
  auto* t=out?nullptr:&song.tracks[i];int id=out?0:t->id;int x=out?edgeX-130:i*w-mixX,sw=out?130:w;
  Box r{x,y,sw-1,b.getHeight()};auto clip=r.getIntersection(b.withRight(edgeX-(out?0:130)));if(clip.isEmpty())continue;
  RGB color=out?mint:RGB(palette[t->colour]);bool active=out?masterSelected:!masterSelected&&id==selected;
  Graphics::ScopedSaveState sc(g);g.reduceClipRegion(clip);
  box(g,r,active?RGB(0xff30313e):out?RGB(0xff252f32):panel);rule(g,x,y,sw-1,3,color);
  center(g,{x+6,y+4,sw-12,23},out?"Master":t->name,14,color,true);
  bind(clip,out?"Master inserts":"Select track",[=,this]{if(out){masterSelected=true;fxIndex=0;}else{select(id);if(right)routing(id);}});
  auto btn=[&](int dx,int top,int wide,String tag,Fn action,bool on=false,RGB tint=violet){
   Box a{x+dx,top,wide,21};box(g,a,on?tint:a.contains(mouse)?edge:rail,4);center(g,a.reduced(2,0),tag,12.5,on?back:white,true);bind(a.getIntersection(clip),tag,action);
  };
  int nfx=(int)(out?song.inserts.size():t->inserts.size());
  btn(8,y+30,sw-16,nfx?String(nfx)+" inserts":"+   Insert",[=,this]{if(!out)select(id);masterSelected=out;fxIndex=0;dock=effects;if(!nfx)insertFX();});
  if(out)btn(8,y+56,sw-16,"Granite",[this]{masterSelected=true;dock=effects;fxIndex=0;},song.limit,mint);
  else btn(8,y+56,sw-16,"+ Effect",[this,id]{select(id);masterSelected=false;dock=effects;insertFX();});
  if(!out){
   int half=(sw-20)/2;
   btn(8,low-27,half,"M",[this,id]{edit("Mute",[&](Song& s){auto& v=s.track(id)->mute;v=!v;});},t->mute,sun);
   btn(12+half,low-27,half,"S",[this,id]{edit("Solo",[&](Song& s){auto& v=s.track(id)->solo;v=!v;});},t->solo,mint);
  }else center(g,{x+4,low-28,sw-8,24},"Stereo out",13,mint,true);
  auto* rr=engine.newest;auto* st=out?nullptr:rr->strip(id);if(!out&&!st)continue;
  float db=out?rr->volume.load():st->db.load();
  int end=low-52,top=y+89;int mid=x+sw/2;
  if(!out&&end-top>92){
   btn(8,y+81,sw-16,t->sendBus?"Send   "+song.track(t->sendBus)->name:"Routing",[this,id]{routing(id);},t->sendBus!=0,color);
   top+=25;
  }
  if(end-top>58){
   auto pan=out?rr->masterBalance.load():st->pan.load();Box area{x+14,top-9,sw-28,20};int mx=mid+roundToInt(pan*(sw-34)*.5f);
   rule(g,x+17,top,sw-34,2,edge);rule(g,mid,top-4,1,10,quiet);dot(g,mx,top+1,4,color);
   bind(area.getIntersection(clip),"Pan / Shift-drag for fine control, double-click to center",[=,this]{
    if(twice){edit("Centered pan",[&](Song& s){(out?s.masterPan:s.track(id)->pan)=0;});return;}
    require(!recordRequest,"Finish recording first");
    if(right){auto s=input("Pan  (-1 to +1)",number(pan,3));if(s.isNotEmpty())edit("Pan",[&](Song& song){(out?song.masterPan:song.track(id)->pan)=s.getFloatValue();});return;}
    rollback=[=,this]{if(auto* strip=engine.newest->strip(id))strip->pan=pan;else engine.newest->masterBalance=pan;};
    drag=[=,this](int dx,int,bool finish){float v=std::clamp(shift?pan+dx*.001f:(mouse.x-mid)*2.f/(sw-34),-1.f,1.f);
     if(finish)edit("Pan",[&](Song& s){(out?s.masterPan:s.track(id)->pan)=v;});else if(auto* strip=engine.newest->strip(id))strip->pan=v;else engine.newest->masterBalance=v;};
   });top+=22;
  }
  float l=out?rr->peakL.load():st->audible?st->peak.load():0;
  float rpeak=out?rr->peakR.load():l;
  float gr=out?rr->reduction.load():st->reduction.load();
  int mh=std::max(10,end-top);
  if(sw>=128&&mh>=45){
   int tx=mid-58;
   label(g,{tx,top-7,23,15},"+12",11,dim,false,Justification::centredRight,true);
   if(mh>74)label(g,{tx,top+mh/2-7,23,15},"-5",11,dim,false,Justification::centredRight,true);
   label(g,{tx,end-8,23,15},"-72",11,dim,false,Justification::centredRight,true);
  }
  meter(g,{mid+13,top,5,mh},l,true);meter(g,{mid+20,top,5,mh},rpeak,true);
  if(gr>0)box(g,{mid+29,top,3,roundToInt(mh*std::min(gr/24.f,1.f))},sun);
  auto dbY=[=](float d){return top+roundToInt((1-faderPos(d))*mh);};
  rule(g,mid-13,top,4,mh,back);for(int v:{0,-5,-15,-30,-60})rule(g,mid-29,dbY(float(v)),34,1,v==0?quiet:edge);
  box(g,{mid-24,dbY(db)-6,26,13},white,3);rule(g,mid-23,dbY(db),24,1,back);
  center(g,{x+2,end+2,sw-6,20},db<=-72?"-inf":number(db,2)+" dB",13,white,true);
  levelControl(Box{x+5,top-6,sw-10,mh+12}.getIntersection(clip),Box{x+2,end+6,sw-6,17}.getIntersection(clip),id,db,true);
 }
}
inline void Studio::writeFX(int channel,int slot,int i,float value,bool commit){
 auto* graph=engine.newest;
 auto& chain=channel?graph->strip(channel)->fx:graph->master;
 for(int k=0;k<int(chain.loaded.size());++k)if(chain.loaded[k].id==slot){
  auto& p=*chain.fx[k];auto& controls=chain.controls[k];
  if(i<0||i>=int(controls.size())||!p.writable(i))return;
  require(!recordRequest,"Finish the take before editing this insert");
  value=std::clamp(value,0.f,1.f);
  p.fromPanel(i,value);controls[i].second=value;
  if(!commit)return;
  auto next=chain.loaded[k];
  if(knownFX(next.name)){
   StringArray values;for(auto& c:controls)values.add(number(c.second,9));
   next.state="p:"+values.joinIntoString(",");
  }else next.settings[p.parameterKey(i)]=value;
  if(next.state!=chain.loaded[k].state||next.settings!=chain.loaded[k].settings){
   doc.edit("Changed "+controls[i].first,[&](Song& s){
    for(auto& f:channel?s.track(channel)->inserts:s.inserts)if(f.id==slot)f=next;
   });
   chain.loaded[k]=std::move(next);autosaveCountdown=35;
  }
  return;
 }
}
inline void Studio::drawFX(Graphics& g,Box b){
 if(!tr()&&!masterSelected)return;
 auto& chain=masterSelected?song.inserts:tr()->inserts;int w=std::clamp(edgeX/4,197,265),y=b.getY()+10,x=w+24;
 button(g,{14,y,w-23,28},"+   Insert effect",[this]{insertFX();},true,violet,"100 Airwindows effects and VST3");
 auto count=(int)chain.size();fxIndex=std::clamp(fxIndex,0,std::max(0,count-1));int visible=(b.getHeight()-60)/28;
 int start=std::max(0,fxIndex-visible+1);
 if(count>visible){
  tool(g,{w+1,y,23,24},minusIcon,"Previous insert",[this]{fxIndex=std::max(0,fxIndex-1);});
  tool(g,{w+1,y+26,23,24},plusIcon,"Next insert",[this,count]{fxIndex=std::min(count-1,fxIndex+1);});
 }
 for(int i=start;i<std::min(count,start+visible);++i){
  auto& a=chain[i];auto text=knownFX(a.name)?a.name:pluginName(a.name);
  button(g,{14,y+37+28*(i-start),w-23,24},String(i+1)+"    "+text+(a.bypass?"   Off":""),[this,i]{
   fxIndex=i;scrollFX=0;if(!right)return;
   int op=menu({"Move up","Move down","Copy","Duplicate","Remove","Paste","Cut"});if(op<0)return;
   if(op>=2){insertAction(op==6?1:op);return;}
   edit("Reordered inserts",[&](Song& s){
    auto& ch=masterSelected?s.inserts:s.track(selected)->inserts;
    int other=i+(op?1:-1);if(other>=0&&other<int(ch.size())){std::swap(ch[i],ch[other]);fxIndex=other;}
   });
  },i==fxIndex,RGB(0xffaba0ed));
 }
 int room=edgeX-x-20;
 if(masterSelected){
  button(g,{x,y,117,28},song.limit?"Granite on":"Granite off",[this]{edit("Master limiter",[](Song& s){s.limit=!s.limit;});},song.limit,mint);
  int span=(room-144)/2;
  slider(g,{x+136,y,span-12,32},"Drive",song.drive,0,24," dB",[this](float v){edit("Limiter drive",[&](Song& s){s.drive=v;});},violet,"g.drive",[this](float v){auto& r=*engine.newest;r.mod.adjust(r.limiter.p[granite::kGain],v);});
  slider(g,{x+146+span,y,span-6,32},"Ceiling",song.ceiling,-18,0," dB",[this](float v){edit("Limiter ceiling",[&](Song& s){s.ceiling=v;});},violet,"g.ceiling",[this](float v){auto& r=*engine.newest;r.mod.adjust(r.limiter.p[granite::kCeiling],v);});
  y+=46;
 }else if(tr()->sound!=group&&tr()->side){
  int span=(room-166)/2;
  button(g,{x,y,140,27},"0.4 Duck   /   "+song.track(tr()->side)->name,[this]{
   StringArray labels{"Off"};vector<int> ids{0};for(auto& t:song.tracks)if(t.id!=selected&&t.sound!=group){labels.add(t.name);ids.push_back(t.id);}
   auto n=menu(labels);if(n>=0)edit("Sidechain source",[&](Song& s){s.track(selected)->side=ids[n];});
  },tr()->side,mint);
  if(tr()->side){
   slider(g,{x+155,y,span-15,32},"Key trim",tr()->keyGain,0,36," dB",[this](float v){adjustParam(selected,&Track::keyGain,v,true,"Detector trim");},violet,{},[this](float v){adjustParam(selected,&Track::keyGain,v,false,{});});
   slider(g,{x+165+span,y,span-6,32},"Release",tr()->relMs,1,1200," ms",[this](float v){adjustParam(selected,&Track::relMs,v,true,"Duck release");},violet,{},[this](float v){adjustParam(selected,&Track::relMs,v,false,{});});
  }
  y+=46;
 }
 if(!count){label(g,{x,y+12,room,26},"Add an insert to edit its parameters.",16,quiet);return;}
 auto& fx=chain[fxIndex];auto title=knownFX(fx.name)?fx.name:pluginName(fx.name);
 label(g,{x,y,room-188,26},title,18,white,true);
 button(g,{edgeX-190,y,83,26},"Bypass",[this]{edit("Effect bypass",[&](Song& s){auto& fx=(masterSelected?s.inserts:s.track(selected)->inserts)[fxIndex];fx.bypass=!fx.bypass;});},fx.bypass,sun);
 button(g,{edgeX-99,y,82,26},"Remove",[this]{insertAction(4);});
 if(safeMode||unavailable(fx.id)){
  button(g,{x,y+34,170,28},safeMode?"Enable plug-ins":"Repair plug-ins...",[this]{if(safeMode)enablePlugins();else repairMenu();},true,sun);
  label(g,{x+186,y+34,room-190,28},"Saved settings retained",14,quiet);
  return;
 }
 if(fx.bypass)return;
 auto& active=masterSelected?engine.newest->master:engine.newest->strip(selected)->fx;
 int liveIndex=active.index(fx.id);if(liveIndex<0)return;
 auto& params = active.controls[liveIndex];int countParams=(int)params.size();y+=35;
 if(customFX(fx.name)){
  auto id=masterSelected?0:selected,slot=fx.id;
  button(g,{x,y,174,28},"Open "+fx.name,[this,id,slot]{openSpectrum(id,slot);},true,violet);
  if(fx.name==dynamicsID){
   int k=CurveFX::decode(fx.state).key;
   button(g,{x+186,y,std::min(206,room-186),28},k?"Key   "+song.track(k)->name:"Key   /   Self",[this,id,slot]{pickDetector(id,slot);},k!=0,mint);
   auto* p=active.local[liveIndex].proc;
   if(room>545)label(g,{x+406,y,room-410,26},"Reduction   "+number(p->fullReduction.load(),1)+" dB    /    EQ   "+number(p->maxReduction.load(),1)+" dB",13,quiet);
  }
  y+=36;
 }
 if(pluginKey(fx.name)){button(g,{x,y,176,28},safeMode?"Enable plug-ins":"Open native editor",[this]{pluginWindow();});label(g,{x+190,y,room-190,26},String(countParams)+" exposed parameters    /    scroll for more",13,quiet);y+=36;}
 if(!countParams){label(g,{x,y,room,24},"Fixed processor  /  No exposed controls",14,quiet);return;}
 int cols=std::clamp(room/158,1,4),span=room/cols,rows=std::max(1,(b.getBottom()-y)/44);
 scrollFX=std::clamp(scrollFX,0,std::max(0,(countParams+cols-1)/cols-rows));
 for(int j=0;j<cols*rows;++j){
  int i=j+scrollFX*cols;if(i>=countParams)break;
  auto nm=params[i].first;if(nm.isEmpty())nm="Control "+String(i+1);
  auto key="fx."+String(fx.id)+"."+active.fx[liveIndex]->parameterKey(i);
  if(!active.fx[liveIndex]->writable(i)){
   label(g,{x+j%cols*span,y+j/cols*44,span-18,34},nm+"  /  "+number(params[i].second,2),12,dim);continue;
  }
  int channel=masterSelected?0:selected;
  auto change=[this,channel,slot=fx.id,i](float v,bool commit){writeFX(channel,slot,i,v,commit);};
  slider(g,{x+j%cols*span,y+j/cols*44,span-18,34},nm,nativePanel&&nativeLink.slot==fx.id?nativeLink.processor->read(i):params[i].second,0,1,"",
   [change](float v){change(v,true);},violet,key,[change](float v){change(v,false);});
 }
}
inline void Studio::drawAudio(Graphics& g,Box b){
 int y=b.getY()+14;
 if(!tr()||tr()->sound!=wave){
  button(g,{16,y,173,31},"Add recording track",[this]{addTrack(wave);},true,mint);
  button(g,{200,y,146,31},"Import audio",[this]{importFile();});return;
 }
 button(g,{16,y,178,30},tap==0?"Device input":tap<0?"Master output":song.track(tap)?"From  "+song.track(tap)->name:"Missing input",[this]{
  if(recordRequest)return;StringArray opts{"Device input","Master output"};vector<int> ids{0,-1};
  for(auto& t:song.tracks)if(t.id!=selected){opts.add(t.name);ids.push_back(t.id);}
  int i=menu(opts);if(i>=0)tap=ids[i];
 });
 if(tap>0)button(g,{206,y,118,30},pre?"Pre-fader":"Post-fader",[this]{pre=!pre;});
 else meter(g,{210,y+13,108,6},engine.inputPeak);
 button(g,{338,y,104,30},recordRequest?"Stop take":"Record",[this]{record();},true,red);
 button(g,{454,y,103,30},"Import",[this]{importFile();});
 auto* c=region();y+=50;if(!c||!c->audio){
  label(g,{16,y,edgeX-32,38},"Select a microphone in Audio & MIDI, or record a mixer channel. Monitoring is off.",15,quiet);return;
 }
 button(g,{16,y,98,29},"Reverse",[this]{timingEdit("Reversed clip",[&](Song& s){auto* c=s.track(selected)->clip(focused);c->reverse=!c->reverse;});},c->reverse);
 button(g,{126,y,105,29},"Normalize",[this]{timingEdit("Normalized clip",[&](Song& s){auto* c=s.track(selected)->clip(focused);auto& a=*c->audio;int k=(int)(c->offset*a.rate);auto peak=a.b.getMagnitude(k,std::min(a.b.getNumSamples()-k,roundToInt(s.duration(*c)*a.rate)));if(peak>.00001)c->gain=std::min(100.f,.89125f/peak);});});
 button(g,{243,y,144,29},"Slice to sampler",[this]{
  auto c=*region();auto& a=*c.audio;
  auto sample=make_shared<Audio>();sample->rate=a.rate;int start=int(c.offset*a.rate),len=std::min(a.b.getNumSamples()-start,roundToInt(song.duration(c)*a.rate));
  require(len>1,"Slice too short");sample->b.setSize(2,len);for(int i=0;i<2;++i)sample->b.copyFrom(i,0,a.b,i,start,len);
  sample->b.applyGain(c.gain);if(c.reverse)sample->b.reverse(0,len);sample->index();int id=0;
  edit("Added sampler",[&](Song& s){auto& t=s.add(sampler,c.name);t.sample=sample;id=t.id;});select(id);dock=instrument;ensureTrack();
 });
 int w=(edgeX-434)/2;
 slider(g,{408,y,w-10,34},"Fade in",c->fadeIn,0,2," s",[this](float f){timingEdit("Fade in",[&](Song& s){s.track(selected)->clip(focused)->fadeIn=f;});});
 slider(g,{420+w,y,w-8,34},"Fade out",c->fadeOut,0,2," s",[this](float f){timingEdit("Fade out",[&](Song& s){s.track(selected)->clip(focused)->fadeOut=f;});});
 y+=48;Box view{17,y,edgeX-34,b.getBottom()-y-11};box(g,view,back,5);auto& a=*c->audio;
 auto col=RGB(palette[tr()->colour]);
 for(int j=0;j<view.getWidth();++j){auto u=j/double(view.getWidth()),duration=song.duration(*c);
  int k=std::clamp(int((c->offset+(c->reverse?1-u:u)*duration)*a.rate/128),0,(int)a.peaks.size()-1);
  double gain=c->gain*std::min({1.,u*duration/std::max(c->fadeIn,.0000001),(1-u)*duration/std::max(c->fadeOut,.0000001)});
  int h=std::max(1,roundToInt(view.getHeight()*.46*std::min(1.,a.peaks[k]*gain)));
  rule(g,j+view.getX(),view.getCentreY()-h,1,h*2,col);}
 bind(view,"Seek inside audio",[this,view]{seek(region()->at+region()->len*(mouse.x-view.getX())/view.getWidth());});
}
}

inline void va::Studio::openSignature(){
 auto* channel=engine.newest->strip(selected);if(!channel||!channel->signature||!tr()->signature)return;
 auto voice=channel->signature;auto original=tr()->signature;int id=selected;
 auto panel=make_unique<sg::Panel>(dataRoot().getChildFile("Singularity"),false);
 auto* ui=panel.get();ui->state.sound=*original;ui->compare=*original;ui->message="Type A W S E D F to play";
 ui->hostNote=[this,id](int n,float v){engine.send({Action::trigger,id,n,v});};
 ui->hostReset=[this]{engine.send({Action::resetTimes,0,7});};
 ui->hostPanic=[this]{engine.send({Action::panic});};
 ui->octave=std::clamp(octave,0,7);
 ui->readHost=[voice,ui]{ui->live.budget=voice->budget.load();ui->live.stolen=voice->steals.load();};
 ui->monitorPatch=[voice](const sg::Sound& s){voice->publish(s);};
 ui->hostPlay=[this]{playStop();};
 ui->hostSustain=[this](bool b){shiftSustain(b);};
 ui->applyPatch=[ui]{if(auto* d=ui->findParentComponentOfClass<DialogWindow>())d->exitModalState(1);};
 ui->startTimerHz(24);releaseKeys();
 auto bounds=Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
 auto scale=std::min({1.f,(bounds.getWidth()-60.f)/1180,(bounds.getHeight()-90.f)/790});
 ui->setSize(int(1180*scale),int(790*scale));
 auto result=DialogWindow::showModalDialog("VORTEX Singularity",ui,this,back,true,true,true);
 ui->releaseKeys();voice->publish(*original);
 if(result==1&&song.track(id)&&song.track(id)->signature==original)
  edit("Applied Singularity sound",[&](Song& s){s.track(id)->setSignature(ui->state.sound);});
}
