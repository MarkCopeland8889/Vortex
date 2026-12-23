#pragma once
namespace va {
inline void Studio::setTool(bool edit){
 if(drag)cancelDrag();
 editTool=edit;noteFocus=true;
 say(edit?"Edit   /   Draw, trim ends or drag vertically for velocity. Right-click deletes.":"Select   /   Drag a box or move notes. Right-click deletes.");
}
inline void Studio::setTranspose(int shift){
 int v=std::clamp(shift,-6,6);
 std::set<int> ids;for(auto& t:song.tracks)if(t.pitched())ids.insert(t.id);
 if(recordRequest||ids.empty()){song.pitchShift=v;syncPlay(true);refreshTimelines(ids);}
 else timingEdit("Project transpose",[&](Song& s){s.pitchShift=v;},ids);
 say("Project transpose   "+String(v)+" st   /   Pitched MIDI only");
}
inline void Studio::setVelocity(int value,bool enabled){
 velocity=std::clamp(value,1,127);engine.fixedVelocity=enabled?velocity:0;
}
inline String Studio::setBuffer(int frames){
 require(!recordRequest,"Finish the take before changing the audio buffer");
 auto* device=devices.getCurrentAudioDevice();
 requestedBuffer=frames;engine.quantum=std::min(frames,block);
 if(!device)return "No audio device. Processing block only.";
 auto current=device->getCurrentBufferSizeSamples();
 auto target=frames?frames:previousBuffer;
 if(!target||target==current)return "Device buffer   "+String(current)+" samples";
 if(!device->getAvailableBufferSizes().contains(target))
  return String(frames)+" sample processing blocks   /   Device stays at "+String(current)+" samples";
 auto setup=devices.getAudioDeviceSetup();
 if(!previousBuffer){previousBuffer=current;bufferDevice=setup.outputDeviceName;}
 auto original=setup;setup.bufferSize=target;
 auto error=devices.setAudioDeviceSetup(setup,false);
 if(error.isNotEmpty()){
  auto restore=devices.setAudioDeviceSetup(original,false);
  return restore.isNotEmpty()?"Check Audio & MIDI   /   "+restore:"Device kept previous buffer   /   "+error;
 }
 auto* active=devices.getCurrentAudioDevice();
 return active?"Device buffer   "+String(active->getCurrentBufferSizeSamples())+" samples":"Check Audio & MIDI";
}
inline void Studio::restoreBuffer(){
 if(previousBuffer&&devices.getAudioDeviceSetup().outputDeviceName==bufferDevice){
  auto status=setBuffer(0);if(!devices.getCurrentAudioDevice()||devices.getCurrentAudioDevice()->getCurrentBufferSizeSamples()!=previousBuffer)say(status);
 }
 previousBuffer=requestedBuffer=0;bufferDevice.clear();engine.quantum=0;
}
inline void Studio::setMonitor(int quality){
 require(!recordRequest,"Finish the take before changing low latency mode");
 require(!quality||(tr()&&tr()->sound!=group),"Select an instrument or audio channel");
 shelf.stop();
 engine.monitor=quality;
 if(quality){
  monitorQuality=quality;
  say(quality==1?"Low latency   /   Direct   /   Selected channel only":"Low latency   /   Track FX   /   Selected channel only");
 }else{say("Full mix restored");restoreBuffer();}
}
inline void Studio::monitorMenu(){
 PopupMenu p;p.addSectionHeader("Low latency   /   Experimental");
 p.addItem(1,"Off   /   Full mix",true,engine.monitor==0);
 p.addItem(2,"Direct   /   Instrument only",true,engine.monitor==1);
 p.addItem(3,"Track FX   /   Keep channel inserts",true,engine.monitor==2);
 auto* device=devices.getCurrentAudioDevice();
 auto sizes=device?device->getAvailableBufferSizes():Array<int>{};
 p.addSectionHeader("Buffer   /   "+String(device?device->getCurrentBufferSizeSamples():0)+" samples on device");
 p.addItem(4,"Original device buffer",true,requestedBuffer==0);
 for(int amount:{32,64,128,256,512,1024}){
  bool supported=sizes.contains(amount);
  p.addItem(100+amount,String(amount)+(supported?" samples":" samples   /   processing only"),supported||amount<=block,requestedBuffer==amount);
 }
 p.addSeparator();p.addItem(5,"Audio and MIDI settings...");
 int i=p.show();if(!i)return;
 if(i<=3){setMonitor(i-1);return;}
 if(i==5){audioSettings();return;}
 if(!engine.monitor.load())setMonitor(monitorQuality);
 say(setBuffer(i==4?0:i-100));
}
inline void Studio::drawPlayTools(Graphics& g,Box b){
 bool full=b.getWidth()>=410;
 int x=b.getX(),y=b.getY(),h=b.getHeight();
 auto control=[&](int w,String name,Fn fn,bool on,RGB color,String tip){
  button(g,{x,y,w,h},name,fn,on,color,tip);x+=w+4;
 };
 if(dock==piano){
  control(full?68:28,full?"Select":"S",[this]{setTool(false);},!editTool,violet,"Select / Move and delete   1   or toggle with F2");
  control(full?54:28,full?"Edit":"E",[this]{setTool(true);},editTool,violet,"Edit / Draw, trim, change velocity and delete   2   or toggle with F2");
 }
 int amount=engine.transpose.load();
 auto value=(amount>0?String("+"):String{})+String(amount);
 control(full?119:41,full?"Key shift  "+value+" st":value+" st",[this]{
  StringArray options;for(int i=-6;i<=6;++i)options.add((i>0?String("+"):String{})+String(i)+(i?" semitones":"   Original"));
  int i=menu(options,engine.transpose.load()+6);if(i>=0)setTranspose(i-6);
 },amount!=0,mint,"Project transpose for pitched MIDI   /   -6 to +6 semitones");
 bool active=engine.monitor.load()!=0;
 control(full?113:33,full?"Low latency":"LL",[this]{if(right)monitorMenu();else setMonitor(engine.monitor?0:monitorQuality);},active,mint,"Low latency   /   Experimental selected channel monitor");
 control(full?34:24,"...",[this]{monitorMenu();},false,violet,"Monitor quality and buffer size");
 if(active&&b.getRight()-x>115){
  int size=engine.lastSize.load();
  auto labelText=String(engine.monitor==1?"Direct":"Track FX")+(size?"   "+String(size)+" samples":String("   /   Selected channel"));
  if(requestedBuffer&&requestedBuffer!=size)labelText+="   /   "+String(requestedBuffer)+" requested";
  label(g,{x+4,y,b.getRight()-x-6,h},labelText,12,mint);
 }
}
inline void Studio::drawPerformance(Graphics& g,int left,int y,int ky){
 button(g,{left,y,63,23},String(gridSize)+" x "+String(gridSize),[this]{
  StringArray items;for(int i=4;i<=maxRows;++i)items.add(String(i)+" x "+String(i));auto n=menu(items,gridSize-4);
  if(n>=0){releaseKeys();gridSize=n+4;inversion=std::min(inversion,gridSize-1);voicing=std::min(voicing,gridSize);padX=padY=-1;syncPlay(true);}
 },false,violet,"Voicing grid size");
 button(g,{left+67,y,53,23},"Build",[this]{buildChords=!buildChords;revoiceHeld();say(buildChords?"Build on   /   Keep the octave and add each new chord tone":"Build off   /   Standard chord voicings");},buildChords,mint,"Build / Keep the octave root on all higher rows");
 button(g,{left+124,y,78,23},"Inversions",[this]{inversions=!inversions;revoiceHeld();},inversions,mint,"Rotate chord tones or hold the bass and spread upper voices");
 Box padBox{left,y+28,202,std::max(21,ky-y-34)};
 bool fixed=engine.fixedVelocity>0;
 button(g,{left-69,y,62,23},fixed?"Vel "+String(velocity):"Vel off",[this]{setVelocity(velocity,!engine.fixedVelocity.load());},fixed,mint,"Fixed velocity / Enable or disable for played and recorded notes");
 Box railBox{left-65,padBox.getY(),54,padBox.getHeight()};
 box(g,railBox,rail,5);
 int vx=railBox.getCentreX(),bottom=railBox.getBottom()-6,span=std::max(1,railBox.getHeight()-12);
 int vy=bottom-roundToInt((velocity-1)*span/126.f);
 rule(g,vx-1,bottom-span,3,span,edge);rule(g,vx-1,vy,3,bottom-vy,fixed?mint:dim);
 dot(g,vx,vy,5,fixed?mint:dim);
 bind(railBox,"Velocity / Click to follow, click again to keep. Drag to set.",[=,this,old=velocity]{
  if(right){auto v=input("Fixed velocity 1 to 127",String(velocity));if(v.isNotEmpty())setVelocity(v.getIntValue(),true);return;}
  follow([=,this]{setVelocity(old,fixed);});
  drag=[=,this](int,int,bool){setVelocity(1+roundToInt(126.f*(bottom-mouse.y)/span),true);say("Velocity   "+String(velocity));};
 },MouseCursor::PointingHandCursor);
 box(g,padBox,rail,5);
 auto gx=[&](float a){return left+roundToInt(padBox.getWidth()*a/gridSize);};
 auto gy=[&](float a){return padBox.getBottom()-roundToInt(padBox.getHeight()*a/gridSize);};
 int column=std::clamp(inversion,0,gridSize-1),row=std::clamp(voicing-1,0,gridSize-1);
 if(voicing)box(g,{gx(float(column)),gy(float(row+1)),gx(float(column+1))-gx(float(column)),gy(float(row))-gy(float(row+1))},mint.withAlpha(.18f),3);
 for(int i=1;i<gridSize;++i){
  rule(g,gx(float(i)),padBox.getY(),1,padBox.getHeight(),edge);
  rule(g,left,gy(float(i)),padBox.getWidth(),1,edge);
 }
 float u=padX<0?(column+.5f)/gridSize:padX,v=padY<0?(row+.5f)/gridSize:padY;
 dot(g,left+roundToInt(u*(padBox.getWidth()-1)),padBox.getBottom()-1-roundToInt(v*(padBox.getHeight()-1)),std::clamp(padBox.getHeight()/(gridSize*2),2,7),voicing?mint:dim);
 bind(padBox,"Voicing / Hold typing keys to play. Move the dot to change the chord. Click again to release.",[this,padBox]{
  if(right){voicing=inversion=0;padX=padY=-1;revoiceHeld();return;}
  follow([this,old=voicing,col=inversion,x=padX,y=padY]{
   voicing=old;inversion=col;padX=x;padY=y;revoiceHeld();
  });
  drag=[this,padBox](int,int,bool){
   int prev=voicing*16+inversion;
   padX=std::clamp(float(mouse.x-padBox.getX())/(padBox.getWidth()-1),0.f,1.f);
   padY=std::clamp(float(padBox.getBottom()-1-mouse.y)/(padBox.getHeight()-1),0.f,1.f);
   // For equal rectangular cells the greatest overlap with a circular dot is
   // in the cell containing its centre. Keep the drawn dot continuous.
   inversion=std::min(gridSize-1,int(padX*gridSize));
   voicing=1+std::min(gridSize-1,int(padY*gridSize));
   if(prev!=voicing*16+inversion){
    revoiceHeld();
    say(voicingName(voicing)+"   /   "+(inversions?"Inversion ":"Spread ")+String(inversion)+(typing?"   /   Play typing keys":"   /   K enables typing keys"));
   }
  };
 },MouseCursor::PointingHandCursor);
}
}
