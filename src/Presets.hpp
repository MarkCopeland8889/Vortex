#pragma once
namespace va {
inline String presetType(int i){return StringArray{"All","Chords","Arp","Strum","Sampler Pad"}[i];}
inline void copyPads(Track& t,const Track& from){
 t.factory=from.factory;t.padSide=from.padSide;t.padState=from.padState;t.pads=from.pads;t.padNames=from.padNames;
}
inline void Studio::savePreset(int type,String name){
 if(name.isEmpty())name=input("Save "+presetType(type)+" preset",{});
 if(name.isEmpty())return;
 require(!recordRequest,"Finish recording before saving presets");
 auto p=make_shared<Song>();p->name=name.substring(0,128);p->presetKind=type;
 if(type==4){require(tr()&&tr()->sound==kit,"Select a Sampler Pad");copyPads(p->add(kit),*tr());}
 else p->generator=song.generator;
 require(presetRoot!=File{},"No preset location");
 auto result=song;result.saved.push_back(p);result.validate();
 SessionIO::write(presetRoot.getChildFile(p->uid+".vtxpreset"),*p);
 doc.edit("Saved preset",[&](Song& s){s.saved.push_back(p);});autosaveCountdown=35;say("Saved "+name+" in this project and Global");
}
inline void Studio::recall(const Song& p){
 p.validate();int type=p.presetKind;releaseKeys();
 if(type==4){
  require(tr()&&tr()->sound==kit&&p.tracks.size()==1&&p.tracks[0].sound==kit,"Select a Sampler Pad track to load this preset");
  edit("Loaded "+p.name,[&](Song& s){copyPads(*s.track(selected),p.tracks[0]);});padIndex=0;return;
 }
 require(type>0&&type<4,"Invalid performance preset");
 auto& cfg=song.generator;auto& z=p.generator;
 if(type==1){
  cfg.voicing=z.voicing;cfg.inversion=z.inversion;cfg.rotate=z.rotate;cfg.build=z.build;cfg.grid=z.grid;cfg.advanced=z.advanced;cfg.keys=z.keys;padX=padY=-1;
  for(auto& [key,list]:cfg.keys)for(auto& v:list){
   if(v.style==1){cfg.arpSpeed=z.arpSpeed;cfg.lines=z.lines;cfg.mode=z.mode;cfg.direction=z.direction;cfg.range=z.range;cfg.gate=z.gate;cfg.swing=z.swing;cfg.extraA=z.extraA;}
   if(v.style==2){cfg.strumSpeed=z.strumSpeed;cfg.strokes=z.strokes;cfg.strumSwing=z.strumSwing;cfg.focus=z.focus;cfg.reverse=z.reverse;cfg.extraS=z.extraS;}
  }
 }else if(type==2){
  cfg.arpSpeed=z.arpSpeed;cfg.arp=z.arp;cfg.lines=z.lines;cfg.mode=z.mode;cfg.direction=z.direction;cfg.range=z.range;cfg.gate=z.gate;cfg.swing=z.swing;cfg.extraA=z.extraA;
  if(cfg.arp)cfg.strum=0;
 }else{
  cfg.strumSpeed=z.strumSpeed;cfg.strum=z.strum;cfg.strokes=z.strokes;cfg.strumSwing=z.strumSwing;cfg.focus=z.focus;cfg.reverse=z.reverse;cfg.extraS=z.extraS;
  if(cfg.strum)cfg.arp=0;
 }
 engine.send({Action::resetTimes,0,1<<(type-1)});passView[type]=0;lineView=0;syncPlay(true);say("Loaded "+p.name);
}
inline void Studio::presets(int kind){
 String query;bool all=false;
 for(;;){
  PopupMenu m;m.addItem(1,"Search all presets...");if(kind)m.addItem(2,"Save "+presetType(kind)+" preset...");
  if(kind&&kind!=4)m.addItem(3,"Clear "+presetType(kind));
  if(kind==4){m.addItem(4,"Blank pad");m.addItem(5,"Original drum kit");}
  vector<shared_ptr<Song>> list;vector<File> files;
  auto show=[&](String title,bool local){
   if(local)list=song.saved;
   else if(presetRoot!=File{}){
    auto append=[&](File dir){
     if(!dir.isDirectory()||dir.isSymbolicLink()||dir.getParentDirectory().isSymbolicLink())return;
     for(auto file:dir.findChildFiles(File::findFiles,false,"*.vtxpreset"))if(!file.isSymbolicLink())files.push_back(file);
    };
    append(presetRoot);
    if(!verify&&!previousData().getParentDirectory().isSymbolicLink())append(previousData().getChildFile("Presets04"));
    std::sort(files.begin(),files.end(),[](auto& a,auto& b){return a.getLastModificationTime()>b.getLastModificationTime();});
   }
   m.addSectionHeader(title);int found=0;
   for(int i=0;i<int(local?list.size():files.size());++i){
    int type;String name;
    if(local){type=list[i]->presetKind;name=list[i]->name;}
    else{auto root=XmlDocument(files[i]).getDocumentElement(true);if(!root)continue;type=root->getIntAttribute("presetKind");name=root->getStringAttribute("name");}
    if(type<1||type>4||(!all&&kind&&kind!=type))continue;
    String text=name+"   /   "+presetType(type);if(!text.containsIgnoreCase(query))continue;
    m.addItem(100+i+(local?0:int(list.size())),text);++found;
   }
   if(!found)m.addItem(6,"No matching presets",false);
  };
  show("This project",true);show("Global",false);
  vector<SoundChoice> library;std::vector<File> sounds;
  if(all&&query.isNotEmpty()){
   PopupMenu instruments;int matches=0;
   int index=0;
   for(auto& sound:signatureSounds()){
    String text="VORTEX Singularity   /   "+String(sound.name);
    if(text.containsIgnoreCase(query)){instruments.addItem(1500000+index,text);++matches;}++index;
   }
   index=0;
   for(auto& patch:patches){
    if(String(patch.name).containsIgnoreCase(query)){instruments.addItem(1000000+index,patch.name);++matches;}
    ++index;
   }
   if(!verify){
    auto dir=dataRoot().getChildFile("Sounds");
    for(auto f:dir.findChildFiles(File::findFiles,false,"*.vtxsound"))
     if(!f.isSymbolicLink()&&f.getFileNameWithoutExtension().containsIgnoreCase(query)){
      instruments.addItem(2000000+int(sounds.size()),f.getFileNameWithoutExtension()+"   /   Saved sound");sounds.push_back(f);++matches;
     }
   }
   for(auto& item:soundChoices())if((item.name+" "+item.family).containsIgnoreCase(query)){
    instruments.addItem(3000000+int(library.size()),item.name+"   /   "+item.family);library.push_back(item);++matches;
   }
   if(matches)m.addSubMenu("Instrument sounds   ("+String(matches)+")",instruments);
  }
  int i=m.show();if(!i)return;
  if(i>=3000000){applySound(library.at(i-3000000),true);return;}
  if(i>=1000000){
   Track voice;
   if(i>=2000000){auto saved=SessionIO::read(sounds.at(i-2000000));require(saved.tracks.size()==1&&saved.tracks[0].midi()&&saved.tracks[0].sound!=external,"Invalid native sound");voice=saved.tracks[0];}
   else if(i>=1500000){voice.preset(singularity);voice.setSignature(signatureSounds().at(i-1500000));voice.name=voice.patchName;}
   else{auto& patch=patches[i-1000000];voice.loadPatch(patch);voice.name=patch.name;}
   int id=0;edit("Added instrument preset",[&](Song& s){
    auto& t=s.add(voice.sound);id=t.id;voice.id=id;voice.clips.clear();voice.lanes={};voice.inserts.clear();voice.sendBus=voice.parent=voice.side=0;t=voice;
   });select(id);dock=instrument;ensureTrack();return;
  }
  if(i==1){query=input("Find a preset across Vortex",query);all=true;continue;}
  if(i==2)savePreset(kind);
  if(i==3){Song empty;empty.presetKind=kind;empty.name=presetType(kind)+" defaults";recall(empty);}
  if(i==4||i==5)loadKit(i==5);
  if(i>=100){i-=100;if(i<int(list.size()))recall(*list.at(i));else recall(SessionIO::read(files.at(i-list.size())));}
  return;
 }
}
inline void Studio::resetTimes(){
 int i=menu({"Advanced Chords","Arp Order","Strum Order","All three"});
 if(i<0)return;
 int mask=i==3?7:1<<i;
 engine.send({Action::resetTimes,0,mask});
 for(int k=1;k<=3;++k)if(mask&(1<<(k-1)))passView[k]=0;
 if(mask&2)lineView=0;
 say("Next trigger starts at T1");
}
inline void Studio::toggleGenerator(int k){
 auto& z=song.generator;releaseKeys();
 if(k==1){
  if(z.advanced||voicing){lastVoice=voicing;wasAdvanced=z.advanced;voicing=0;z.advanced=false;}
  else {voicing=lastVoice;z.advanced=wasAdvanced;if(!z.advanced&&!voicing)voicing=1;}
 }else if(k==2){if(arp){lastA=arp;arp=0;}else{arp=z.arpSpeed;z.strum=0;}}
 else{if(z.strum){lastS=z.strum;z.strum=0;}else{z.strum=z.strumSpeed;arp=0;}}
 syncPlay(true);
}
inline void Studio::speedBar(Graphics& g,Box area,int k,bool vertical){
 auto& gen=song.generator;bool a=k==2;int extra=a?gen.extraA:gen.extraS;
 int value=a?arp:gen.strum;RGB color=a?mint:violet;
 Order rates{1,2,4,8,16,32,64,128,256};if(extra&1)rates.push_back(12);if(extra&2)rates.push_back(24);
 std::sort(rates.begin(),rates.end());int units=int(rates.size())*2+5,done=0;
 int len=vertical?area.getHeight():area.getWidth();
 vector<Box> boxes;box(g,area,rail,4);
 for(auto d:rates){
  int low=len*done/units;done+=d<=16&&(d&(d-1))==0?3:2;int hi=len*done/units;
  Box cell=vertical?area.withY(area.getY()+low).withHeight(hi-low):area.withX(area.getX()+low).withWidth(hi-low);
  boxes.push_back(cell);bool active=d==value;
  if(active)box(g,cell,color,2);
  if(vertical)rule(g,cell.getX(),cell.getY(),cell.getWidth(),1,panel);else rule(g,cell.getX(),cell.getY(),1,cell.getHeight(),panel);
  if(cell.getHeight()>=8&&cell.getWidth()>=13){
   String name=(cell.getWidth()>40?String("1/"):String{})+String(d);
   label(g,cell,name,std::min({12.f,float(cell.getHeight()),cell.getWidth()*1.6f/name.length()}),active?back:quiet,true,Justification::centred,true);
  }
 }
 bind(area,presetType(k)+" rate   /   Click to follow or drag to set",[=,this,oldA=arp,oldS=gen.strum]{
  if(right){popGenerator(k);return;}
  follow([=,this]{arp=oldA;song.generator.strum=oldS;syncPlay(true);});
  drag=[=,this](int,int,bool end){
   int pos=std::clamp(vertical?mouse.y-area.getY():mouse.x-area.getX(),0,len-1);
   int i=0;while(i+1<int(boxes.size())&&pos>=(vertical?boxes[i].getBottom()-area.getY():boxes[i].getRight()-area.getX()))++i;
   int rate=rates[i];arp=a?rate:0;song.generator.strum=a?0:rate;engine.rateA=arp;engine.rateS=song.generator.strum;
   if(a)lastA=rate;else lastS=rate;
   say(presetType(k)+"   1/"+String(rate));if(end)syncPlay(true);
  };
 },MouseCursor::PointingHandCursor);
}
inline void Studio::performanceRow(Graphics& g,Box b){
 auto& z=song.generator;int y=b.getY(),x=9,w=b.getWidth();bool small=w<1120;
 auto add=[&](int size,String caption,Fn fn,bool on=false,RGB color=violet,String tip={}){
  button(g,{x,y,size,24},caption,fn,on,color,tip);x+=size+4;
 };
 add(small?58:72,"Chords",[this]{toggleGenerator(1);},z.advanced||voicing);
 add(small?32:78,small?"...":"Advanced",[this]{popGenerator(1);},false,violet,"Advanced Chords");
 int gap=std::max(0,(w-(small?636:766))/2);
 for(int k:{2,3}){
  int rate=k==2?arp:z.strum;
  add(small?72:94,presetType(k)+(rate?" 1/"+String(rate):""),[this,k]{toggleGenerator(k);},rate!=0,k==2?mint:violet);
  if(gap>45){speedBar(g,{x,y,gap-6,24},k,false);x+=gap;}
  add(small?34:48,"Edit",[this,k]{popGenerator(k);},false,violet,presetType(k)+" Order");
 }
 add(small?62:74,"Presets",[this]{presets(0);});
 add(small?68:86,small?"Reset T1":"Reset to T1",[this]{resetTimes();});
 add(62,"Rec Q",[this]{song.generator.quant=!song.generator.quant;syncPlay(true);},z.quant,mint,"Quantize first note while recording");
 add(60,gridName(z.gridRecord),[this]{
  StringArray choices;Order d{1,2,4,8,12,16,24,32,48,64,96,128,256};for(int k:d)choices.add("1/"+String(k));
  int i=menu(choices);if(i>=0){song.generator.gridRecord=4./d[i];syncPlay(true);}
 },false,violet,"Record quantize grid");
}
}
