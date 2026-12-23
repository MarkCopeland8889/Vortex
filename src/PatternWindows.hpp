#pragma once
namespace va {
struct PatternWindow final:DocumentWindow{
 Studio& app;
 PatternWindow(Studio& s,int kind):DocumentWindow("Vortex   /   "+StringArray{"","Advanced Chords","Arp Order","Strum Order"}[kind],back,allButtons),app(s){
  setUsingNativeTitleBar(true);setResizable(true,true);setResizeLimits(865,490,4500,2500);
  setContentOwned(new FloatingConsole(s,kind),true);centreAroundComponent(&s,1040,kind==1?572:510);
 }
 void closeButtonPressed()override{app.releaseKeys();setVisible(false);}
};
inline void Studio::popGenerator(int k){
 auto& window=generators[k];if(!window)window=make_unique<PatternWindow>(*this,k);
 window->setVisible(true);window->toFront(true);window->getContentComponent()->grabKeyboardFocus();
}
inline Variation& Studio::editVariation(){
 auto& z=song.generator;z.advanced=true;
 auto& v=z.keys[editKey];if(v.empty())v.push_back({std::max(1,voicing),inversion});
 auto& index=passView[1];index=std::clamp(index,0,int(v.size())-1);return v[index];
}
inline String recognize(Order pitches,int shift){
 if(pitches.empty())return "Empty";
 std::set<int> pcs;for(int p:pitches)pcs.insert(p%12);
 for(int p:pitches){
  std::set<int> rel;for(int n:pcs)rel.insert((n-p%12+12)%12);
  static const std::map<std::set<int>,String> forms={
   {{0},""},{{0,4,7}," major"},{{0,3,7}," minor"},{{0,3,6}," dim"},{{0,4,8}," aug"},
   {{0,2,7}," sus2"},{{0,5,7}," sus4"},{{0,4,7,10},"7"},{{0,4,7,11},"maj7"},
   {{0,3,7,10},"m7"},{{0,3,6,10},"m7b5"},{{0,2,4,7,11},"maj9"},{{0,2,3,7,10},"m9"}
  };
  auto i=forms.find(rel);if(i!=forms.end())return keyNames[(12+p+shift)%12]+i->second;
 }
 StringArray names;for(int p:pitches)if(p+shift>=0&&p+shift<=127)names.add(noteName(p+shift));
 return names.joinIntoString(" ");
}
inline void Studio::drawGenerator(Graphics& g,Box b,int k){
 int w=b.getWidth(),h=b.getHeight(),right=w-254;auto& z=song.generator;
 auto color=k==2?mint:violet;bool a=k==2,ch=k==1;
 auto btn=[&](int x,int y,int width,String caption,Fn action,bool active=false){
  button(g,{x,y,width,28},caption,action,active,color);
 };
 box(g,{0,0,w,54},panel);
 label(g,{19,8,200,36},ch?"Advanced Chords":presetType(k)+" Order",20,white,true);
 btn(220,13,84,"Presets",[this,k]{presets(k);});
 btn(310,13,103,"Save preset",[this,k]{savePreset(k);});
 btn(419,13,76,"Clear",[this,k]{Song p;p.presetKind=k;p.name="Defaults";recall(p);});
 btn(w-260,13,111,"Reset to T1",[this]{resetTimes();});
 bool on=ch?z.advanced:a?arp!=0:z.strum!=0;
 btn(w-141,13,122,presetType(k)+(on?" on":" off"),[this,k]{
  if(k==1){song.generator.advanced=!song.generator.advanced;if(!song.generator.advanced){lastVoice=voicing;voicing=0;wasAdvanced=true;}syncPlay(true);}
  else toggleGenerator(k);
 },on);
 lineView=std::clamp(lineView,0,int(z.lines.size())-1);
 if(z.mode!=2)lineView=0;
 auto& passes=a?z.lines[lineView]:z.strokes;
 int count=ch?(z.keys.contains(editKey)?int(z.keys.at(editKey).size()):1):int(passes.size());
 int& tab=passView[k];tab=std::clamp(tab,0,count-1);
 int y=73;
 label(g,{18,y,63,26},"Times",14,quiet,true);
 int step=std::min(43,(w-160)/16);
 for(int i=0;i<count;++i)btn(80+i*step,y,step-4,"T"+String(i+1),[this,k,i]{passView[k]=i;},tab==i);
 if(count<16)btn(80+count*step,y,33,"+",[this,k]{
  auto& cfg=song.generator;int& t=passView[k];
  auto append=[&](auto& list){if(list.size()<16){list.push_back(list.at(t));t=int(list.size())-1;}};
  if(k==1){editVariation();append(cfg.keys.at(editKey));}else append(k==2?cfg.lines.at(lineView):cfg.strokes);syncPlay(true);
 });
 if(count>1)btn(w-86,y,67,"Delete",[this,k]{
  auto& cfg=song.generator;int& t=passView[k];auto remove=[&](auto& list){if(list.size()>1&&t<int(list.size())){list.erase(list.begin()+t);t=std::max(0,t-1);}};
  if(k==1)remove(cfg.keys.at(editKey));else remove(k==2?cfg.lines.at(lineView):cfg.strokes);syncPlay(true);
 });
 rule(g,18,116,w-36,1,edge);
 if(ch){
  auto v=z.keys.contains(editKey)?z.keys.at(editKey).at(tab):Variation{std::max(1,voicing),inversion};
  auto pitches=v.custom?v.notes:shapeNotes(editKey,v.shape,v.spread);
  int width=right-42;int kh=(h-260)/2;
  label(g,{20,128,240,26},"Output   /   Pencil",15,white,true);
  btn(right-246,128,110,"Clear notes",[this]{auto& x=editVariation();x.custom=true;x.notes.clear();syncPlay(true);});
  btn(right-130,128,40,"-",[this]{baseOct=std::max(-1,baseOct-1);});
  btn(right-84,128,40,"+",[this]{baseOct=std::min(7,baseOct+1);});
  auto keyboard=[&](int y,bool lower){
   int base=(baseOct+1)*12,limit=std::min(128,base+48),whites=0;
   for(int n=base;n<limit;++n)if(!MidiMessage::isMidiNoteBlack(n))++whites;
   float unit=width/float(whites);
   for(int layer=0;layer<2;++layer){
    int i=0;for(int n=base;n<limit;++n){
     bool dark=MidiMessage::isMidiNoteBlack(n);int x=20+roundToInt(i*unit);if(!dark)++i;if(layer!=int(dark))continue;
     Box key=dark?Box{x-roundToInt(unit*.31),y,roundToInt(unit*.62),kh*3/5}:Box{x,y,20+roundToInt(i*unit)-x-1,kh};
     bool active=lower?engine.pressedKeys[n].load():engine.lit[n].load();
     bool assigned=lower?editKey==n:std::find(pitches.begin(),pitches.end(),n)!=pitches.end();
     box(g,key,active?mint:dark?RGB(0xff13141b):RGB(0xffd8d9e5),3);
     if(assigned)box(g,{key.getX()+2,key.getBottom()-7,key.getWidth()-4,5},violet,2);
     if(n%12==0)center(g,key.withTrimmedTop(kh-28),noteName(n),11,back,true);
     bind(key,noteName(n),[=,this]{
      if(lower){
       if(editKey!=n){editKey=n;passView[1]=0;}
       if(!this->right){if(!song.generator.advanced||!song.generator.keys.contains(n)){editVariation();syncPlay(true);}press(n);drag=[this,n](int,int,bool end){if(end)release(n);};}
       return;
      }
      auto& x=editVariation();x.custom=true;x.notes=pitches;
      if(assigned)std::erase(x.notes,n);else if(x.notes.size()<16)x.notes.push_back(n);
      std::sort(x.notes.begin(),x.notes.end());syncPlay(true);
     },lower?MouseCursor::PointingHandCursor:MouseCursor::CrosshairCursor);
    }
   }
  };
  keyboard(166,false);int mid=174+kh;
  label(g,{20,mid,width/2-5,30},noteName(editKey)+"   /   "+recognize(pitches,0),16,white,true);
  label(g,{20+width/2,mid,width/2,30},"Output   "+recognize(pitches,song.pitchShift),16,mint,true);
  label(g,{20,mid+33,width,23},"Trigger keys    /    Right-click to select without playing",13,quiet);
  keyboard(mid+62,true);
  box(g,{right,130,234,h-150},panel,8);
  int x=right+14;
  label(g,{x,142,206,24},noteName(editKey)+"    /    T"+String(tab+1),16,white,true);
  btn(x,176,206,v.custom?"Custom notes":voicingName(v.shape),[this]{
   StringArray menuItems;for(int n=0;n<=maxRows;++n)menuItems.add(voicingName(n));
   int i=menu(menuItems);if(i>=0){auto& v=editVariation();v.shape=i;v.custom=false;syncPlay(true);}
  });
  btn(x,212,94,"Build",[this]{buildChords=!buildChords;revoiceHeld();},buildChords);
  btn(x+100,212,106,"Inversions",[this]{inversions=!inversions;revoiceHeld();},inversions);
  btn(x,248,206,(inversions?"Inversion   ":"Spread   ")+String(v.spread),[this]{
   StringArray options;for(int i=0;i<12;++i)options.add(String(i));int n=menu(options);if(n>=0){auto& x=editVariation();x.spread=n;x.custom=false;syncPlay(true);}
  });
  btn(x,294,206,StringArray{"Use live settings","Arp","Strum","Chord only"}[v.style],[this]{
   int n=menu({"Use live settings","Arp","Strum","Chord only"});if(n>=0){editVariation().style=n;syncPlay(true);}
  });
  btn(x,330,206,"Edit Arp Order",[this]{popGenerator(2);});
  btn(x,366,206,"Edit Strum Order",[this]{popGenerator(3);});
  btn(x,407,206,"Remove assignment",[this]{song.generator.keys.erase(editKey);passView[1]=0;syncPlay(true);});
  return;
 }
 auto mutate=[this,k](int i,bool remove){
  auto& z=song.generator;auto& order=(k==2?z.lines.at(lineView):z.strokes).at(passView[k]);
  if(remove){if(i<int(order.size()))order.erase(order.begin()+i);}else if(order.size()<16)order.push_back(i);
  syncPlay(true);
 };
 if(a){
  for(int i=0;i<3;++i)btn(18+112*i,132,105,StringArray{"Per run","Per press","Timelines"}[i],[this,i]{song.generator.mode=i;passView[2]=lineView=0;syncPlay(true);},z.mode==i);
  if(z.mode==2){
   int total=int(z.lines.size());
   btn(365,132,160,"Timeline "+String(lineView+1)+" / "+String(total),[this,total]{StringArray opts;for(int i=0;i<total;++i)opts.add("Timeline "+String(i+1));int i=menu(opts,lineView);if(i>=0){lineView=i;passView[2]=0;}});
   btn(531,132,96,"+ Timeline",[this]{auto& v=song.generator.lines;v.push_back(Passes{Order{}});lineView=int(v.size())-1;passView[2]=0;syncPlay(true);});
   if(total>1)btn(633,132,120,"Remove line",[this]{auto& v=song.generator.lines;v.erase(v.begin()+lineView);passView[2]=lineView=0;syncPlay(true);});
  }
 }else label(g,{18,130,w-40,30},"One sweep per chord   /   Speed sets the gap between consecutive notes",15,quiet);
 auto& order=passes.at(tab);
 label(g,{18,175,w-140,25},order.empty()?"Automatic order   /   Click a note number to start a custom order":"Custom order   /   Click a step to remove it",14,quiet,true);
 btn(w-122,170,101,"Clear order",[this,k]{auto& z=song.generator;(k==2?z.lines.at(lineView):z.strokes).at(passView[k]).clear();syncPlay(true);});
 int dx=(w-36)/16;
 for(int i=0;i<16;++i){
  int x=18+i*dx;
  if(i<int(order.size()))btn(x,207,dx-5,String(order[i]),[mutate,i]{mutate(i,true);},true);
  else{box(g,{x,207,dx-5,28},panel,4);center(g,{x,207,dx-5,28},"-",13,dim);}
  btn(x,252,dx-5,String(i+1),[mutate,i]{mutate(i+1,false);});
 }
 int speed=a?arp:z.strum;
 label(g,{18,305,113,29},speed?"1 / "+String(speed):"Rate off",17,color,true);
 speedBar(g,{127,305,w-149,29},k,false);
 int extra=a?z.extraA:z.extraS;
 for(int i=0;i<2;++i)btn(18+i*86,351,80,i?"1/24":"1/12",[this,a,i]{auto& z=song.generator;(a?z.extraA:z.extraS)^=1<<i;syncPlay(true);},extra&(1<<i));
 float swing=a?z.swing:z.strumSwing;
 slider(g,{210,346,200,34},"Swing",swing*50+50,50,95,"%",[this,a](float v){auto& z=song.generator;(a?z.swing:z.strumSwing)=(v-50)/50;syncPlay(true);},color);
 if(a){
  btn(430,351,134,StringArray{"Up","Down","Up and down","Shuffle"}[z.direction],[this]{int n=menu({"Up","Down","Up and down","Shuffle"});if(n>=0){song.generator.direction=n;syncPlay(true);}});
  btn(572,351,110,String(z.range)+" octave"+(z.range==1?"":"s"),[this]{auto& r=song.generator.range;r=r%3+1;syncPlay(true);});
  slider(g,{702,346,w-726,34},"Gate",z.gate*100,1,100,"%",[this](float v){song.generator.gate=v/100;syncPlay(true);},color);
 }else{
  btn(430,351,118,z.reverse?"Descending":"Ascending",[this]{song.generator.reverse=!song.generator.reverse;syncPlay(true);},z.reverse);
  btn(556,351,160,z.focus?"Focus   "+String(z.focus):"Focus off",[this]{StringArray opts{"Off"};for(int i=1;i<=16;++i)opts.add("Note "+String(i));int n=menu(opts);if(n>=0){song.generator.focus=n;syncPlay(true);}});
 }
 label(g,{18,402,w-36,30},a?"Each key or hand-played chord remembers its own order.":"Hold Shift to let the sweep finish after you release the keys.",14,quiet);
}
}
