#pragma once
#include "../src/Studio.hpp"
namespace va {
inline int verify05(File dir){
 dir.createDirectory();auto log=dir.getChildFile("release05.txt");
 log.replaceWithText("Vortex 0.5 / generated sessions and 48 kHz simulated callbacks\n");
 int checks=0;
 try{
  auto check=[&](bool ok,String name){require(ok,name);++checks;log.appendText("PASS "+name+"\n");};
  auto views=dir.getSiblingFile("views");views.createDirectory();
  auto capture=[&](Component& c,String name){
   auto image=c.createComponentSnapshot(c.getLocalBounds());
   TemporaryFile tmp(views.getChildFile(name+".png"));
   {auto stream=tmp.getFile().createOutputStream();require(stream&&PNGImageFormat{}.writeImageToStream(image,*stream),"Preview write failed");}
   require(tmp.overwriteTargetFileWithTemporary(),"Cannot commit preview");
  };
  auto app=make_unique<Studio>(true);auto& u=*app;auto& e=u.engine;
  Buffer output(2,1024);
  auto render=[&](int total){
   float peak=0;while(total){int n=std::min(total,317);e.process(nullptr,0,output.getArrayOfWritePointers(),2,n);e.collect();peak=std::max(peak,output.getMagnitude(0,n));total-=n;}
   return peak;
  };
  {
   auto old=executable().getParentDirectory().getParentDirectory().getParentDirectory().getChildFile("out/Vortex-0.4.0/Examples/Violet Hours.vtxsong");
   auto root=dir.getChildFile("Compatibility/Vortex-0.5.0/StudioData");
   auto earlier=previousData(root);auto f=earlier.getChildFile("Projects/Example/Violet Hours.vtxsong");
   auto original=example();SessionIO::write(f,original);
   if(old.existsAsFile())require(old.copyFileTo(f),"Unable to prepare 0.4 example");
   else require(f.replaceWithText(f.loadFileAsString().replace("version=\"4\"","version=\"3\"")),"Legacy fixture");
   auto outside=dir.getChildFile("Compatibility/External.vtxsong"),recovery=earlier.getChildFile("Recovery/Take/Autosave.vtxsong");
   recovery.getParentDirectory().createDirectory();require(f.copyFileTo(outside)&&f.copyFileTo(recovery),"Legacy recent and recovery fixtures");
   earlier.getChildFile("Recent.txt").replaceWithText(f.getFullPathName()+"\n"+outside.getFullPathName()+"\n"+outside.getFullPathName());
   vector<File> files;recentSongs(earlier,files);
   check(files.size()==3&&previousSong(outside,earlier)&&previousSong(f,earlier)&&!SessionIO::currentVersion(f),"0.4 local, external recent and recovery discovery with deduplication");
   auto before=f.loadFileAsString();bool legacy=false;auto prior=SessionIO::read(f,&legacy);
   u.collectProjects(File(),earlier);
   check(u.oldProjects.size()==3&&u.recent.size()==3,"All three generated 0.4 entries enter the common project list");
   u.home=true;u.setSize(1280,830);capture(u,"Projects05");
   check(std::any_of(u.hits.begin(),u.hits.end(),[&](auto& h){return h.tip==f.getFullPathName();}),"Legacy project is clickable on the unfiltered Projects screen");
   if(previousData().isDirectory()){
    u.collectProjects(dataRoot(),previousData());
    u.setSize(1440,1000);auto view=u.createComponentSnapshot(u.getLocalBounds());
    int hits=0,songs=0,recoveries=0;
    for(auto& name:u.oldProjects){
     if(File(name).isAChildOf(previousData().getChildFile("Recovery")))++recoveries;else ++songs;
     if(std::any_of(u.hits.begin(),u.hits.end(),[&](auto& h){return h.tip==name;}))++hits;
    }
    log.appendText("Adjacent 0.4 data, metadata only. Songs "+String(songs)+", recoveries "+String(recoveries)+", selectable on first page "+String(hits)+"\n");
   }
   u.openFile(f);render(256);
   check(legacy&&u.song.uid!=prior.uid&&u.doc.file==File{}&&u.doc.dirty&&u.protectedSource==f,"0.4 opens as an unsaved copy with its own identity");
   auto next=root.getChildFile("Projects/Reopened.vtxsong");u.doc.save(next);
   auto copy=SessionIO::read(next,&legacy);
   check(!legacy&&SessionIO::currentVersion(next)&&copy.uid==u.song.uid&&before==f.loadFileAsString(),"0.5 save and reopen preserve the 0.4 original");
   if(old.existsAsFile()&&old.withFileExtension("wav").existsAsFile()){
    auto r=make_unique<Renderer>(copy,48000,Catalog{},true);
    auto target=dir.getChildFile("Compatibility/Reopened.wav");bounce(*r,target,copy.length());
    auto a=readSound(old.withFileExtension("wav")),b=readSound(target);
    check(a->b.getNumSamples()==b->b.getNumSamples(),"0.4 and 0.5 example renders have identical length");
    float diff=0;
    for(int c=0;c<2;++c)for(int i=0;i<a->b.getNumSamples();++i)diff=std::max(diff,std::abs(a->b.getSample(c,i)-b->b.getSample(c,i)));
    log.appendText("Peak absolute sample difference "+String(diff,10)+"\n");
    check(diff<.00001f,"0.4 Violet Hours audio matches after upgrading and reopening");
   }
  }
  {
   Song s;auto& t=s.add(keys);auto& c=s.region(t,0,4,"Legato");
   s.note(c,60,0,.5);s.note(c,64,0,3);s.note(c,65,1,.5);s.note(c,60,2,.25);
   auto length=[&](int id){for(auto n:u.region()->notes)if(n.id==id)return n.len;return -1.;};
   auto select=[&]{u.activate(s);render(100);u.select(t.id,c.id);};
   select();u.legato(0);render(100);
   check(length(c.notes[0].id)==2&&length(c.notes[1].id)==3,"Legato by pitch reaches next note on that row only");
   select();u.legato(1);render(100);
   check(length(c.notes[0].id)==1&&length(c.notes[1].id)==1&&length(c.notes[2].id)==1&&length(c.notes[3].id)==.25,"Any-pitch Legato ignores simultaneous starts and leaves final notes alone");
   select();u.notes.insert(c.notes[0].id);u.legato(1);render(100);
   check(length(c.notes[0].id)==1&&length(c.notes[1].id)==3,"Legato selection uses the whole region as context");
  }
  {
   Song s;s.bpm=120;s.limit=false;s.add(keys);auto& gen=s.generator;gen.arp=16;
   auto start=[&]{u.activate(s);render(32);u.playStop();render(32);u.record();render(16);};
   auto stop=[&]{u.releaseKeys();render(32);u.playStop();render(32);u.timerCallback();render(32);};
   auto attacks=[&]{Order a;for(auto& event:e.take.events)if(event.vel>0)a.push_back(event.key);return a;};
   start();u.press(67);u.press(60);render(1800);u.press(64);u.press(59);render(6000);u.release(67);render(12000);
   check(attacks()==Order{60,64,59,60},"Late presses and releases preserve one ascending Arp pulse across the held set");stop();
   gen.lines={{{3,1}}};start();for(int k:{69,60,67,64})u.press(k);render(20200);
   check(attacks()==Order{67,60,64,69},"Advanced manual order addresses sorted pitches and includes unlisted keys");stop();
   gen.lines={{{}}};gen.arp=128;start();Order expected;
   for(int k=80;k>=60;--k)u.press(k);for(int k=60;k<=80;++k)expected.push_back(k);render(16300);
   check(attacks()==expected,"Twenty-one held MIDI notes stay in one arpeggio");stop();
  }
  {
   auto drag=[](SpectrumWindow& w,int x,int y,int a,int b,int mods=ModifierKeys::leftButtonModifier){
    auto tm=Time::getCurrentTime();juce::Point<float> start{float(x),float(y)};
    auto event=[&](int i,int j,bool down){return MouseEvent(Desktop::getInstance().getMainMouseSource(),juce::Point<float>{float(i),float(j)},ModifierKeys(down?mods:0),1,0,0,0,0,&w,&w,tm,start,tm,1,i!=x||j!=y);};
    w.mouseDown(event(x,y,true));if(x!=a||y!=b)w.mouseDrag(event(a,b,true));w.mouseUp(event(a,b,false));
   };
   auto eq=std::make_shared<SpectrumProcessor>(eqID,String{},48000);
   auto ui=make_unique<SpectrumWindow>(eq,CurveFX{},"Self",[]{},true);
   drag(*ui,126,228,196,185);
   check(ui->config.count==1&&ui->config.bands[0].hz>55&&ui->config.bands[0].db>1,"EQ add and drag changes frequency and gain");
   drag(*ui,196,185,196,185,ModifierKeys::rightButtonModifier);
   check(ui->config.bands[0].bypass,"Right-click individually bypasses a point");ui->history(false);
   for(int i=0;i<21;++i)drag(*ui,66+42*i,290,66+42*i,290);
   check(ui->config.count==20&&CurveFX::decode(ui->config.encode()).count==20,"EQ caps input and restores all 20 points");
   auto dyn=std::make_shared<SpectrumProcessor>(dynamicsID,String{},48000);
   auto d=make_unique<SpectrumWindow>(dyn,CurveFX{},"Kick",[]{},true);
   d->createComponentSnapshot(d->getLocalBounds());drag(*d,533,435,533,435);drag(*d,335,201,590,201);
   check(d->config.sections==1&&d->zone==0&&d->config.spectral,"Pencil creates a new spectral region");
   drag(*d,335,165,383,165);check(std::abs(d->xpos(d->config.zones[0].low)-383)<2,"Section edges can be resized");
   CurveFX a;a.count=2;a.bands[0]={100,10,.15f,2,0,1};a.bands[1]={10000,-10,1};
   auto straight=a.gain(1000);a.bands[0].join=2;
   check(std::abs(straight)<.01f&&std::abs(a.gain(1000)-5)<.01f,"Linear and exponential joins alter the actual gain curve");
   a.whole.attack=.1f;
   check(CurveFX::decode(a.encode()).encode()==a.encode(),"Parameter boundaries round-trip exactly");
   bool rejected=false;try{CurveFX::decode("1,21,0");}catch(...){rejected=true;}check(rejected,"Out-of-range insert state rejected");
   auto feed=[&](SpectrumProcessor& p,CurveFX state,float drive=1.f){
    p.reset();p.publish(state);Buffer buf(2,256),key(2,256);
    float error=0,peak=0;
    for(int j=0;j<128;++j){
     for(int i=0;i<256;++i){
      auto x=.4f*float(std::sin(tau*i*4/256)),y=.4f*float(std::cos(tau*i*24/256));
      buf.setSample(0,i,x);buf.setSample(1,i,y);
      key.setSample(0,i,drive*x);key.setSample(1,i,drive*x);
     }
     p.keyedProcess(buf,256,&key);
     for(int i=0;i<256;++i){
      float ref=j<8?0.f:.4f*float(std::cos(tau*i*24/256));
      error=std::max(error,std::abs(buf.getSample(1,i)-ref));
     }
     if(j>=8)peak=std::max(peak,buf.getMagnitude(0,256));
    }
    return std::array<float,4>{buf.getMagnitude(0,0,256),buf.getMagnitude(1,0,256),error,peak};
   };
   auto flat=feed(*eq,{});
   check(eq->latency()==2048&&flat[2]<.00002f&&eq->meter[32]>-10,"Unity reconstructs at the reported delay and the live spectrum measures 750 Hz");
   CurveFX p;p.count=1;p.bands[0]={750,-12,1};
   auto cut=feed(*eq,p);check(cut[0]<.11f&&cut[0]>.095f&&cut[1]>.39f,"Bell cuts the selected tone by 12 dB and preserves high frequencies");
   p.bands[0].bypass=true;check(feed(*eq,p)[0]>.3999f,"Bypassed point restores level");
   CurveFX key;key.volume=false;key.spectral=true;key.whole.depth=14;
   auto duck=feed(*dyn,key);
   check(duck[0]<.1f&&duck[1]>.399f&&dyn->maxReduction.load()>13,"Overlap EQ ducks the keyed 750 Hz component and preserves 4500 Hz");
   key.sections=1;key.zones[0]={600,850};key.zones[0].enabled=false;
   check(feed(*dyn,key)[0]>.399f,"Disabled spectral section protects an overlapping frequency");
   key.sections=0;key.volume=true;key.spectral=false;key.whole.depth=6;key.rms=true;
   auto wide=feed(*dyn,key);
   check(std::abs(wide[0]-.2f)<.01f&&std::abs(wide[1]-.2f)<.01f&&feed(*dyn,key,0)[0]>.399f,"RMS max duck limits the full-band reduction and a silent key releases it");
   key.limit=true;key.ceiling=-18;
   check(feed(*dyn,key,0)[3]<=toGain(-18)+.00001f,"Limiter enforces the sample ceiling even on the first peak");
   CurveFX show;show.count=5;show.bands[0]={64,4,.75f,2,1};show.bands[1]={260,-3,2};
   show.bands[2]={750,6,1.35f,2,0,2};show.bands[3]={2800,-2,1};show.bands[4]={8600,3,1,2,2};
   ui->config=show;ui->point=2;ui->publish();feed(*eq,show);ui->timerCallback();capture(*ui,"EQ");
   key.spectral=true;key.limit=false;key.whole.depth=4;key.sections=2;key.zones[0]={60,195};key.zones[1]={380,1190};
   key.zones[1].depth=11;d->config=key;d->zone=1;d->publish();feed(*dyn,key);d->timerCallback();capture(*d,"Dynamics");
  }
  {
   Song s;s.name="Singularity   /   Two voices";s.bpm=100;s.limit=false;
   auto& t=s.add(singularity,"Singularity");int id=t.id;
   auto& c=s.region(t,0,4,"Motion");s.note(c,60,0,2);s.note(c,64,0,2);
   c.notes[0].expression={60,sg::Root,0,2,0,0};c.notes[1].expression={60,sg::Third,1,2,1,0};
   auto& from=s.add(keys,"Silent keys");int source=from.id;from.ghost=true;
   auto& keyPart=s.region(from,0,4,"Trigger");s.note(keyPart,60,0,1);
   CurveFX k;k.key=source;k.spectral=true;k.whole.threshold=-60;
   k.sections=1;k.zones[0]={250,1300};k.zones[0].depth=3;
   CurveFX p;p.count=1;p.bands[0]={440,3,1};
   s.track(id)->inserts.push_back({eqID,p.encode(),false,s.next++});
   s.track(id)->inserts.push_back({dynamicsID,k.encode(),false,s.next++});
   s.track(id)->lanes.get("singularity.macro.16","Macro 16").insert(0,.37f);
   auto f=dir.getChildFile("Singularity05.vtxsong");SessionIO::write(f,s);auto saved=SessionIO::read(f);
   auto* t2=saved.track(id);
   check(t2&&t2->sound==singularity&&t2->signature&&t2->signature->name==s.track(id)->signature->name&&t2->clips[0].notes[1].expression.role==sg::Third,"Embedded Singularity patch and note roles survive save and reopen");
   check(t2->inserts.size()==2&&t2->inserts[0].state==p.encode()&&t2->inserts[1].state==k.encode(),"Both insert states and key routing survive save and reopen");
   auto first=make_unique<Renderer>(s,48000,Catalog{},true);std::reverse(saved.tracks.begin(),saved.tracks.end());
   auto second=make_unique<Renderer>(saved,48000,Catalog{},true);
   check(first->lag==4096&&second->lag==4096,"Both insert delays contribute to export alignment");
   float peak=0,diff=0,duck=0;auto* proc=second->strip(id)->fx.local[1].proc;
   for(int i=0;i<188;++i){
    first->render(i*256,256,true);second->render(i*256,256,true);peak=std::max(peak,first->mix.getMagnitude(0,256));duck=std::max(duck,proc->fullReduction.load());
    for(int j=0;j<256;++j)for(int ch=0;ch<2;++ch)diff=std::max(diff,std::abs(first->mix.getSample(ch,j)-second->mix.getSample(ch,j)));
   }
   check(peak>.001f&&duck>1&&diff<.00001f,"Audible keyed Singularity render is independent of track order after recall");
   auto& controls=second->strip(id)->mod.targets;
   check(std::count_if(controls.begin(),controls.end(),[](auto& t){return t.key.startsWith("singularity.macro.");})==16&&
         std::abs(second->strip(id)->signature->engine.macroOverrides()[15]-.37f)<.0001f,"All 16 Singularity macros are selectable and the saved lane drives the synth");
   auto demo=dir.getChildFile("Singularity05.wav");auto offline=make_unique<Renderer>(saved,48000,Catalog{},true);
   bounce(*offline,demo,4.,.5);auto audio=readSound(demo);check(audio->b.getMagnitude(0,audio->b.getNumSamples())>.001f,"WAV export contains the processed instrument");
   u.activate(s);render(128);u.select(id);u.press(60);check(render(20000)>.001f,"Hosted Singularity responds to live keyboard input");u.releaseKeys();render(128);
   auto panel=make_unique<sg::Panel>(dir.getChildFile("Panel05"),false);
   panel->state.sound=*s.track(id)->signature;panel->monitorPatch=[](const sg::Sound&){};panel->applyPatch=[]{};
   panel->hostNote=[](int,float){};panel->hostSustain=[](bool){};panel->hostPanic=[]{};panel->hostPlay=[]{};
   panel->message="Type A W S E D F to play";panel->setSize(1180,790);capture(*panel,"Singularity");
   u.home=false;u.dock=Studio::effects;u.fxIndex=1;u.setSize(1280,830);capture(u,"Inserts05");
   u.insertAction(1);u.select(source);u.insertAction(5);render(64);
   auto& moved=u.song.track(source)->inserts;
   check(moved.size()==1&&moved.front().bypass&&!CurveFX::decode(moved.front().state).key,"Moving Dynamics to its key track clears the reference and bypasses the effect");
  }
  {
   Song s;s.limit=false;auto& t=s.add(keys);int child=t.id;
   auto& c=s.region(t,0,4,"Chord");s.note(c,60,0,1);s.note(c,67,1,1);
   auto bus=s.add(group,"Parent").id;auto aux=s.add(group,"Send").id;
   s.track(child)->parent=bus;s.track(child)->sendBus=aux;s.track(child)->sendDb=-8;
   auto other=s.add(keys,"Direct").id;auto& c2=s.region(*s.track(other),0,4,"Third");s.note(c2,64,0,2);
   auto dry=make_unique<Renderer>(s,48000,Catalog{},true);
   s.track(bus)->inserts.push_back({eqID,{},false,s.next++});
   s.track(aux)->inserts.push_back({eqID,{},false,s.next++});
   s.track(aux)->inserts.push_back({eqID,{},false,s.next++});
   s.inserts.push_back({eqID,{},false,s.next++});
   auto processed=make_unique<Renderer>(s,48000,Catalog{},true);
   Buffer reference(2,32768);float error=0,peak=0;
   for(int x=0;x<32768;x+=256){
    dry->render(x,256,true);processed->render(x,256,true);
    for(int ch=0;ch<2;++ch){
     reference.copyFrom(ch,x,dry->mix,ch,0,256);
     for(int j=0;j<256;++j){
      auto index=x+j-processed->lag;
      float expect=index<0?0:reference.getSample(ch,index),actual=processed->mix.getSample(ch,j);
      peak=std::max(peak,std::abs(expect));error=std::max(error,std::abs(actual-expect));
     }
    }
   }
   check(processed->lag==6144&&peak>.01f&&error<.00002f,"Neutral inserts on group, unequal send and master preserve aligned playback against a direct track");
  }
  log.appendText(String(checks)+" passed\n");return 0;
 }catch(const std::exception& ex){log.appendText("FAIL "+String(ex.what())+"\n");return 1;}
}
}
