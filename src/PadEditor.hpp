#pragma once
namespace va {
inline void Studio::changeGrid(int n){
 releaseKeys();engine.send({Action::panic});
 edit("Resize Sampler Pad",[&](Song& s){s.track(selected)->padSide=n;});
 if(!visiblePad(padIndex,n))padIndex=0;
}
inline void Studio::loadKit(bool drums){
 Song p;p.presetKind=4;p.name=drums?"Original drum kit":"Blank pad";
 auto& t=p.add(kit);
 if(drums)for(int i=0;i<16;++i){
  Voice v;v.start(t,{0,36+i,1,1},48000);
  auto a=make_shared<Audio>();a->b.setSize(2,i==13||i==15?96000:40800);
  for(int j=0;j<a->b.getNumSamples();++j){float f=v.tick(t,48000,.3f);for(int ch=0;ch<2;++ch)a->b.setSample(ch,j,f);}
  a->index();t.pads[i]=a;t.padNames[i]=padLabels[i];
 }
 t.factory=false;recall(p);
}
inline void Studio::assignPad(int id,int slot,PadCopy item){
 require(slot>=0&&slot<36&&song.track(id)&&song.track(id)->sound==kit,"Select a pad");
 edit("Edited pad audio",[&](Song& s){auto& t=*s.track(id);
  t.pads[slot]=item.audio;t.padNames[slot]=item.name.substring(0,60);t.padState[slot]=item.config;
  if(!item.audio&&t.factory)t.padState[slot].mute=true;
 });
 padIndex=slot;
}
inline void Studio::droppedPad(File file,int slot){
 assignPad(selected,slot,{readSound(file),file.getFileNameWithoutExtension()});
}
inline void Studio::clipToPad(int id,int slot,const Region& c){
 require(bool(c.audio),"Drag an audio region onto a pad");
 auto& a=*c.audio;PadSettings p;
 p.lo=c.offset/a.seconds();p.hi=std::min(1.,(c.offset+song.duration(c))/a.seconds());
 p.reverse=c.reverse;p.volume=std::clamp(Decibels::gainToDecibels(c.gain),-72.f,12.f);
 p.attack=float(std::min(10.,c.fadeIn));p.release=float(std::min(10.,c.fadeOut));
 assignPad(id,slot,{c.audio,c.name,p});
}
inline shared_ptr<Audio> renderSlot(const Track& original,int slot){
 auto a=original.pads.at(slot);require(bool(a),"Load a file first");
 auto t=original;auto& p=t.padState[slot];p.mute=false;
 Voice v;v.start(t,{0,36+slot,1.f,1},a->rate);require(v.alive&&v.sampleSpeed>0,"Invisible pad");
 int total=a->b.getNumSamples(),lo=std::clamp(int(total*p.lo),0,total-1),hi=std::clamp(int(std::round(total*p.hi)),lo+1,total);
 double count=std::ceil((hi-lo)/v.sampleSpeed);require(count>=1&&count<=48000000,"Rendered range exceeds the 48 million frame limit");
 auto result=make_shared<Audio>();result->rate=a->rate;result->b.setSize(2,int(count));result->b.clear();
 auto l=result->b.getWritePointer(0),r=result->b.getWritePointer(1);
 for(int i=0;i<int(count);++i)v.renderPad(t,a->rate,l[i],r[i]);
 result->index();return result;
}
inline void Studio::placePad(int id,int slot,int dest,double at,bool original){
 require(song.track(id)&&song.track(dest)&&song.track(dest)->sound==wave,"Drop on an audio track");
 auto& t=*song.track(id);auto asset=original?t.pads[slot]:renderSlot(t,slot);
 require(bool(asset),"Load audio first");auto name=t.padNames[slot];
 timingEdit("Pad to audio track",[&](Song& s){
  auto& c=s.region(*s.track(dest),at,s.audioBeats(at,asset->seconds()),name.isEmpty()?"Sample":name);c.audio=asset;s.extendCycle(c.end());
 },{dest});
}
inline void Studio::padCommand(int op){
 if(!padMode())return;
 auto& t=*tr();int i=padIndex;
 if(op==0){
  FileChooser fc("Assign pad audio",{},"*.wav;*.aif;*.aiff;*.flac;*.mp3");
  if(fc.browseForFileToOpen())droppedPad(fc.getResult(),i);return;
 }
 if(op==5){require(padCopy.has_value(),"Copy a pad first");assignPad(selected,i,*padCopy);return;}
 if(op==4){assignPad(selected,i,{});return;}
 require(bool(t.pads[i]),"Load a sound file first");
 padCopy=PadCopy{t.pads[i],t.padNames[i],t.padState[i]};
 if(op==1)assignPad(selected,i,{});
 else if(op==3)assignPad(selected,(i+1)%(t.padSide*t.padSide),*padCopy);
 else say("Copied pad audio and edits");
}
inline void Studio::drawPads(Graphics& g,Box b){
 int id=dragIntoPad?dragIntoPad:selected;auto* source=song.track(id);if(!source||source->sound!=kit)return;
 auto& t=*source;int n=t.padSide,side=std::clamp(edgeX/3,210,425),x0=side+21;
 int y=b.getY()+7,foot=b.getBottom()-8,top=y+33;
 int w=edgeX-x0-14;auto keys=padKeys(n);padRects.fill({});
 if(!visiblePad(padIndex,n))padIndex=0;
 button(g,{12,y,59,25},String(n)+" x "+String(n),[this,n]{int i=menu({"4 x 4","5 x 5","6 x 6"},n-4);if(i>=0)changeGrid(i+4);});
 button(g,{76,y,70,25},"Presets",[this]{presets(4);});
 button(g,{151,y,60,25},"Save",[this]{savePreset(4);});
 if(side>290)button(g,{216,y,77,25},"Blank",[this]{loadKit(false);});
 if(side>370)button(g,{298,y,74,25},typing?"Keys on":"Keys off",[this]{releaseKeys();typing=!typing;},typing,mint);
 auto tint=RGB(palette[t.colour]);int gap=3;
 for(int i=0;i<n*n;++i){
  int row=i/n,col=i%n,slot=padSlot(row,col);
  auto r=Box::leftTopRightBottom(12+col*side/n,top+row*(foot-top)/n,12+(col+1)*side/n-gap,top+(row+1)*(foot-top)/n-gap);
  padRects[slot]=r;
  bool on=engine.lit[36+slot];auto hue=t.padState[slot].mute?dim:tint;
  box(g,r,on?hue:r.contains(mouse)?edge:slot==padIndex?hue.withAlpha(.24f):rail,4);
  if(slot==padIndex||r.contains(mouse))stroke(g,r,hue,4);
  String name=t.pads[slot]?t.padNames[slot]:t.factory&&slot<16?padLabels[slot]:String{};
  label(g,{r.getX()+5,r.getY(),16,std::min(20,r.getHeight())},String::charToString(keys[i]),12,on?back:hue,true);
  label(g,r.reduced(4,0).withTrimmedLeft(16),name,11.5f,on?back:t.padState[slot].mute?dim:white,true);
  bind(r,noteName(36+slot)+"   /   Play, drag to audio, or right-click for options",[this,id,slot]{
   padIndex=slot;
   if(right){int op=menu({"Assign file...","Cut","Copy","Duplicate to next MIDI slot","Delete","Paste"});if(op>=0)padCommand(op);return;}
   if(twice){padCommand(0);return;}
   press(36+slot);rollback=[this,slot]{release(36+slot);};
   drag=[this,slot,id](int,int,bool end){
    if(!end)return;release(36+slot);
    if(!moved)return;
    if(int where=slotAt(mouse.x,mouse.y);where>=0&&where!=slot){
     auto& t=*song.track(id);assignPad(id,where,{t.pads[slot],t.padNames[slot],t.padState[slot]});return;
    }
    if(mouse.x>=split&&mouse.x<edgeX&&mouse.y<rowsBottom)for(int j=0;j<int(song.tracks.size());++j)
     if(mouse.y>=rowTop(j)&&mouse.y<rowTop(j+1)){placePad(id,slot,song.tracks[j].id,snap(xBeat(mouse.x)),alt||ModifierKeys::getCurrentModifiersRealtime().isAltDown());return;}
   };
  },MouseCursor::DraggingHandCursor);
 }
 int slot=padIndex;auto& asset=t.pads[slot];auto p=padPreview?*padPreview:t.padState[slot];
 int size=std::min(102,(w-24)/5);
 auto update=[this,id,slot](auto apply){edit("Pad controls",[&](Song& s){apply(s.track(id)->padState[slot]);});};
 button(g,{x0,y,size,25},"Load audio",[this]{padCommand(0);});
 button(g,{x0+size+5,y,size,25},"Envelope",[update]{update([](auto& p){p.envelope=!p.envelope;});},p.envelope,mint);
 StringArray names{"Volume","Low-pass","High-pass","Pan"};
 button(g,{x0+2*(size+5),y,size,25},names[padChannel],[this,names]{int i=menu(names,padChannel);if(i>=0)padChannel=i;});
 button(g,{x0+3*(size+5),y,size,25},"Reverse",[update]{update([](auto& p){p.reverse=!p.reverse;});},p.reverse,sun);
 button(g,{x0+4*(size+5),y,size,25},StringArray{"One Shot","Loop","Gate"}[p.mode],[this,p,update]{int i=menu({"One Shot","Loop","Gate"},p.mode);if(i>=0)update([i](auto& p){p.mode=i;});});
 if(w>5*(size+5)+74)button(g,{x0+5*(size+5),y,66,25},"Mute",[update]{update([](auto& p){p.mute=!p.mute;});},p.mute,red);
 Box waveArea{x0,top,w,foot-top-48};box(g,waveArea,back,5);
 int lx=x0+roundToInt(w*p.lo),rx=x0+roundToInt(w*p.hi);
 box(g,{lx,top,rx-lx,waveArea.getHeight()},deck,3);
 if(asset){
  int peaks=int(asset->peaks.size());
  for(int x=0;x<w&&peaks;++x){
   int size=roundToInt(waveArea.getHeight()*.44f*std::min(1.f,asset->peaks[x*peaks/w]));
   rule(g,x+x0,waveArea.getCentreY()-size,1,2*size+1,tint.withAlpha(x+x0>=lx&&x+x0<rx?.58f:.17f));
  }
  if(p.envelope&&rx-lx>2)curveField(g,{lx,top+7,rx-lx,waveArea.getHeight()-14},mint,{id,slot,padChannel,{},names[padChannel]},p.curves[padChannel],.5f,0.,double(rx-lx));
  for(bool left:{true,false}){
   int x=left?lx:rx;rule(g,x-1,top,2,waveArea.getHeight(),white);box(g,{x-5,top,11,10},white,2);
   bind({x-5,top,11,p.envelope?12:waveArea.getHeight()},left?"Trim sample start":"Trim sample end",[this,p,left,w,x0,update]{
    drag=[=,this](int,int,bool done){
     auto next=p;double value=double(mouse.x-x0)/w;
     if(left)next.lo=std::clamp(value,0.,std::max(0.,next.hi-.00001));else next.hi=std::clamp(value,std::min(1.,next.lo+.00001),1.);
     if(done)update([&](auto& cfg){cfg=next;});else padPreview=next;
    };
   },MouseCursor::LeftRightResizeCursor);
  }
  label(g,{x0+9,top+2,w-20,19},"Audio Editor    /    "+noteName(36+slot)+"    "+t.padNames[slot]+"    "+number((p.hi-p.lo)*asset->seconds(),3)+" s",12,white,true);
 }else center(g,waveArea,"Audio Editor    /    Drop audio here or double-click a pad",14,quiet);
 int sizeX=w/6;
 auto param=[&](int i,String name,float PadSettings::*key,float low,float hi,String units){
  auto area=Box{x0+sizeX*i,foot-40,sizeX-10,36};
  if(p.envelope&&i>=4){center(g,area,name+" off",12,dim);return;}
  slider(g,area,name,p.*key,low,hi,units,[=](float value){update([=](auto& p){p.*key=value;});},tint);
 };
 param(0,"Volume",&PadSettings::volume,-72,12," dB");param(1,"Pan",&PadSettings::pan,-1,1,"");
 param(2,"Pitch",&PadSettings::pitch,-48,48," st");param(3,"Fine",&PadSettings::fine,-100,100," ct");
 param(4,"Attack",&PadSettings::attack,0,10," s");param(5,"Release",&PadSettings::release,0,10," s");
}
}
