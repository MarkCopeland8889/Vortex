#pragma once
#include "../src/Plugins.hpp"
namespace va {
inline int verifyPlugins(File folder,String mode,File ext={}){
 folder.createDirectory();
 const auto report=folder.getChildFile(mode+".txt");report.replaceWithText("");
 int good=0,total=0;
 auto test=[&](String name){
  ++total;
  try {
   unique_ptr<Processor> p;
   if (mode=="fl")p=make_unique<Legacy>(flPlugin(),48000,true);
   else if(mode=="native")p=make_unique<Native>(name,48000,"",true);
   else p=make_unique<Legacy>(bankPath().getChildFile(name+"64.dll"),48000,false);
   if(name=="BitDualPan"||name=="PurestGain")p->write(0,.36f);
   ClockInfo clock;Buffer b(2,block);MidiBuffer events;
   double sum=0,diff=0;
   for(int k=0;k<96;++k){
    clock.set(48000,k*block,k*block/24000.,120,4,4,true);
    events.clear();b.clear();
    if(mode=="fl" ||(mode=="native"&&parseDesc(name).isInstrument)){
     if(k==0)events.addEvent(MidiMessage::noteOn(1,60,.8f),0);
     if(k==70)events.addEvent(MidiMessage::noteOff(1,60),0);
    }else for(int i=0;i<block;++i)for(int c=0;c<2;++c)b.setSample(c,i,(float)(.32*std::sin((k*block+i)*.063+c*.4)));
    Buffer dry(b);p->process(b,events,block,clock);
    for(int c=0;c<2;++c)for(int i=0;i<block;++i){
     auto x=b.getSample(c,i);require(std::isfinite(x),"nonfinite");sum+=std::abs(x);diff+=std::abs(x-dry.getSample(c,i));
    }
   }
   if(mode!="fl")require(sum>0.001,"silent output");
   String r="OK  "+p->title()+" params="+String(p->count())+" abs="+number(sum,5)+" delta="+number(diff,6);
   auto raw=p->state();
   if(mode!="fl" && p->count()>0){
    float prev=p->read(0);
    p->write(0,prev<0.5?.75f:.25f);
    p->write(0,prev);
    if(mode=="bank"){
     Legacy restored(bankPath().getChildFile(name+"64.dll"),48000,false,raw);
     require(std::abs(restored.read(0)-prev)<.0001f,"state restore failed");
    }
   }
   p.reset();report.appendText(r+"\n");++good;
  } catch(const std::exception& e){report.appendText("FAIL "+name.substring(0,90)+" "+e.what()+"\n");}
 };
 if(mode=="bank")for(auto n:bankNames())test(n);
 if(mode=="fl")test("FL Studio VSTi");
 if(mode=="native"){
  auto xml=folder.getChildFile("probe.xml");if(probe(ext,xml))return 4;
  auto doc=parseXML(xml);for(auto* c:doc->getChildIterator())test(c->toString());
 }
 report.appendText(String(good)+"/"+String(total)+" passed\n");
 return total>0&&good==total?0:1;
}
}
