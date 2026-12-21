#pragma once
#include "../src/Transport.hpp"
namespace va {
struct Checks {
 File dir,log;int total=0;
 explicit Checks(File path):dir(path),log(path.getChildFile("results.txt")){dir.createDirectory();log.replaceWithText("Vortex studio verification\n");}
 void ok(bool condition,String what){require(condition,what);log.appendText("PASS "+what+"\n");++total;}
 template<class F>void reject(F f,String what){bool refused=false;try{f();}catch(...){refused=true;}ok(refused,what);}
 void run(){
  {
   Song s;s.bpm=120;s.limit=false;auto& t=s.add(keys);auto& c=s.region(t,2,4,"Hidden tails");
   s.note(c,60,-.5,1.);s.note(c,62,3.75,1.);s.note(c,64,-1,.5);s.note(c,65,4,.5);s.note(c,66,-1,1.);
   s.validate();auto list=performance(t,[](double b){return Frame(b*960);});
   ok(list.size()==2&&list[0].start==1920&&list[0].until==2400&&list[1].start==5520&&list[1].until==5760,
     "Clip both MIDI edges and suppress notes fully outside or just touching an edge");
   auto r=make_unique<Renderer>(s,48000);auto& score=r->strip(t.id)->events;
   ok(score.size()==4&&score[0].time==48000&&score[1].time==60000&&score[2].time==138000&&score[3].time==144000,
     "Audio callback receives only the in-region note intervals");
   auto save=dir.getChildFile("overhang.vtxsong");SessionIO::write(save,s);
   auto loaded=SessionIO::read(save);auto& clip=loaded.tracks[0].clips[0];
   ok(clip.notes.size()==5&&clip.notes[0].at==-.5&&clip.notes[1].len==1&&clip.notes[3].at==4,
     "Save and reopen retains off-clip timing and full lengths");
   auto mid=dir.getChildFile("overhang.mid");writeMidi(loaded,mid);Song imported;importMidi(imported,mid,0);
   auto& notes=imported.tracks[0].clips[0].notes;
   ok(notes.size()==2&&notes[0].at==2&&notes[0].len==.5&&notes[1].at==5.75&&notes[1].len==.25,"MIDI export matches clipped playback");
   clip.len=5;auto back=performance(loaded.tracks[0],[](double b){return Frame(b*960);});
   ok(back.size()==3&&back[1].until==6480&&back[2].start==5760,"Extending the clip restores hidden material without moving notes");
   clip.notes[0].at=-100001;reject([&]{loaded.validate();},"Reject out-of-range note data even with overhang enabled");
  }
  {
   ok(harmony(60,0,false,4,0,false,true)==vector<int>{60,64,67,72},"Triad with upper octave doubles the major root");
   ok(harmony(62,0,false,4,0,false,true)==vector<int>{62,65,69,74},"Upper octave follows the played minor chord root");
   auto spread=harmony(48,0,false,4,3,false);auto regular=harmony(48,0,false,4,0);
   ok(spread.front()==48&&spread.back()>regular.back()&&harmony(48,0,false,4,1,true).front()==52,"Anchored spread and true inversion");
   ok(harmony(36,0,false,13,9,false).size()==13,"Ten-row pad supports thirteen distinct pitches");
   Song s;s.limit=false;auto& t=s.add(keys);s.note(s.region(t,0,8,"Line"),64,0,7);
   t.lanes.get("s.tone","Cutoff").points={{0,.2f},{2,.8f}};
   t.lanes.get("pan","Pan").points={{0,1}};
   t.lanes.get("volume","Volume").points={{0,.8f},{4,1}};
   t.inserts.push_back({"PurestGain","",false,s.next++});
   auto insertId="fx."+String(t.inserts[0].id)+".0";
   t.lanes.get(insertId,"Gain").insert(0,.45f);
   auto& stop=s.lanes.get("volume","Volume");stop.shape=1;stop.points={{0,.8f},{4,0}};
   s.setSection({1,145,4,4});
   auto path=dir.getChildFile("lanes.vtxsong");SessionIO::write(path,s);
   auto r=make_unique<Renderer>(SessionIO::read(path),48000,Catalog{},true);
   r->render(0,block,true);r->render(s.frame(1,48000),block,true);
   ok(std::abs(r->strips[0]->t.tone-.5f)<.0001&&r->peakL==0&&r->peakR>.0001,"Reopened synth and pan lanes affect the rendered output");
   ok(std::abs(r->strips.front()->fx.fx[0]->read(0)-.45)<.001,"Airwindows insert automation uses stable insert identity");
   r->render(s.frame(5,48000),block,true);ok(r->peakR==0&&r->song.atBeat(5).tempo==145,"Master step mute and tempo change");
   t.lanes.lanes[0].points[1].at=0;reject([&]{s.validate();},"Reject overlapping automation points");
   s.tracks.clear();s.sections.clear();s.bpm=120;int id=s.add(keys).id;
   auto arp=make_unique<Transport>();arp->publish(make_unique<Renderer>(s,48000));arp->go(.25);arp->send({Action::play});arp->send({Action::arpNote,id,60,.8f});
   arp->process(nullptr,0,nullptr,0,6000);ok(!arp->lit[60],"Off-grid arp waits for the eighth-note boundary");
   arp->process(nullptr,0,nullptr,0,1);ok(arp->lit[60],"Arp enters on the next song-clock sample");
  }
  {
   Song s;auto& t=s.add(keys);auto& c=s.region(t,0,4,"Validation");
   for(int i=0;i<130;++i)s.note(c,60,0,1);
   s.next=999999999;c.notes[1].id=1048575;c.notes[2].id=1048576;c.notes[3].id=s.next-1;
   s.validate();ok(true,"Accept IDs across bit boundaries and sparse high IDs without allocating for the largest ID");
   auto& id=c.notes.back().id;
   id=1048576;reject([&]{s.validate();},"Reject duplicate sparse note ID");
   id=1048575;reject([&]{s.validate();},"Reject duplicate ID at last dense bit");
   id=t.id;reject([&]{s.validate();},"Note and track IDs must be distinct");
   id=-1;reject([&]{s.validate();},"Reject negative ID before indexing");
   id=s.next;reject([&]{s.validate();},"Reject ID at next free number");
  }
  Document d;d.load(example());int rev=d.revision;double before=d.song.bpm;
  d.edit("tempo",[](Song& s){s.tempo(121);});
  reject([&]{d.edit("stale",[](Song&){},rev);},"Reject stale revision");
  reject([&]{d.edit("duplicate",[](Song& s){s.tracks.push_back(s.tracks.front());});},"Reject duplicate track");
  reject([&]{d.edit("invalid group",[](Song& s){auto& g=s.add(group);g.parent=g.id;});},"Reject cyclic folder");
  reject([&]{d.edit("bad path",[](Song& s){s.inserts.push_back({"../../alien","",false,s.next++});});},"Reject unknown effect");
  d.history(false);ok(d.song.bpm==before,"Failure leaves undo intact");d.history(true);ok(d.song.bpm==121,"Redo");
  d.history(false);
  auto file=dir.getChildFile("Violet Hours.vtxsong");
  d.save(file);auto restored=SessionIO::read(file);ok(restored.uid==d.song.uid&&restored.tracks[1].side==d.song.tracks[4].id,"Reopen and retain key routing");
  auto bad=dir.getChildFile("broken.vtxsong");bad.replaceWithText("<invalid/>");reject([&]{SessionIO::read(bad);},"Reject damaged project");
  bad.replaceWithText(file.loadFileAsString().replace("version=\"2\"","version=\"44\""));reject([&]{SessionIO::read(bad);},"Reject future schema");
  d.edit("split",[](Song& s){auto& t=s.tracks[0];s.split(t,t.clips[0].id,1);});
  ok(d.song.tracks[0].clips.size()==5&&d.song.tracks[0].clips.back().at==1,"Split region including held notes");
  d.history(false);
  writeMidi(d.song,dir.getChildFile("score.mid"));Song midi;importMidi(midi,dir.getChildFile("score.mid"),0);midi.validate();
  ok(midi.tracks.size()==7,"Export and parse real multitrack MIDI");
  ok(harmony(62,0,false,4,0)==vector<int>{62,65,69,72},"D minor seventh in C");
  ok(harmony(71,0,false,3,0)==vector<int>{71,74,77},"Diminished leading tone");
  for(int rate:{44100,48000,96000}){
   Song s;s.bpm=120;s.limit=false;s.master=0;auto& t=s.add(kick);auto& c=s.region(t,0,4,"Test");s.note(c,60,1,1);
   auto r=make_unique<Renderer>(s,rate);Frame first=-1;
   for(Frame a=0;a<rate;a+=97){
    r->render(a,97,true);for(int i=0;i<97;++i)if(first<0&&std::abs(r->mix.getSample(0,i))>1.e-7f)first=a+i;
   }
   ok(first==rate/2,"Percussion onset exactly at sample "+String(first)+" / "+String(rate));
  }
  {
   auto tr=make_unique<Transport>();Song s;auto id=s.add(keys).id;tr->selected=id;
   tr->publish(make_unique<Renderer>(s,48000));tr->take.prepare(id,false,48000);
   tr->send({Action::play});tr->send({Action::record});
   auto midiEvent=[&](MidiMessage m,int n){tr->handleIncomingMidiMessage(nullptr,m);tr->process(nullptr,0,nullptr,0,n);};
   midiEvent(MidiMessage::noteOn(1,61,.7f),500);
   midiEvent(MidiMessage::controllerEvent(1,64,127),37);
   midiEvent(MidiMessage::noteOff(1,61),431);
   ok(tr->lit[61]&&tr->take.events.size()==1,"Sustain pedal defers MIDI release");
   midiEvent(MidiMessage::noteOn(1,61,.6f),13);midiEvent(MidiMessage::noteOff(1,61),777);
   midiEvent(MidiMessage::controllerEvent(1,64,0),43);
   ok(!tr->lit[61]&&!tr->pedalDown,"Pedal up releases a retriggered note");
   tr->send({Action::stop});tr->process(nullptr,0,nullptr,0,8);tr->take.put(s);s.validate();
   auto& part=s.tracks[0].clips[0];
   ok(part.notes.size()==2&&s.frame(part.notes.front().len,48000)==968&&s.frame(part.notes.back().len,48000)==790,"MIDI recording prints exact sustained durations");
  }
  for(auto meter:std::array<std::pair<int,int>,5>{{{3,4},{4,4},{5,4},{6,8},{7,8}}}){
   auto tr=make_unique<Transport>();Song s;s.bpm=120;s.num=meter.first;s.den=meter.second;auto id=s.add(keys).id;
   tr->publish(make_unique<Renderer>(s,48000));tr->take.prepare(id,false,48000);tr->send({Action::record});
   tr->process(nullptr,0,nullptr,0,256);tr->send({Action::stop});tr->process(nullptr,0,nullptr,0,13);
   ok(tr->done&&tr->take.used==0&&tr->beat==0,"Cancel count-in "+String(s.num)+"/"+String(s.den));
   tr->done=false;tr->take.prepare(id,false,48000);tr->send({Action::record});
   tr->process(nullptr,0,nullptr,0,(int)s.frame(s.bar(),48000)-1);
   ok(tr->beat==0&&tr->state==1,"Count in holds cursor for "+String(s.frame(s.bar(),48000))+" samples");
   tr->process(nullptr,0,nullptr,0,1);tr->note(id,60,.8f);tr->process(nullptr,0,nullptr,0,1234);tr->send({Action::stop});tr->process(nullptr,0,nullptr,0,1);
   tr->take.put(s);s.validate();ok(s.tracks[0].clips[0].notes.size()==1&&s.frame(s.tracks[0].clips[0].notes.front().len,48000)==1234,"Close held note at exactly 1234 frames");
  }
  {
   auto t=make_unique<Transport>();Song s;int id=s.add(wave).id;t->publish(make_unique<Renderer>(s,48000));
   t->take.prepare(id,true,48000);t->send({Action::play});t->send({Action::record});
   Buffer input(1,500);input.clear();input.setSample(0,200,.42f);t->process(input.getArrayOfReadPointers(),1,nullptr,0,500);
   t->send({Action::stop});t->process(nullptr,0,nullptr,0,32);t->take.put(s);
   auto f=dir.getChildFile("input.vtxsong");SessionIO::write(f,s);auto copy=SessionIO::read(f);
   ok(std::abs(copy.tracks[0].clips[0].audio->b.getSample(1,200)-.42f)<.00001,"Synthetic mono input to stereo recording and media reopen");
   auto again=dir.getChildFile("Media copy").getChildFile("saved.vtxsong");
   SessionIO::write(again,copy);auto check=SessionIO::read(again);
   auto clip=check.tracks[0].clips[0];check.tracks[0].clips.push_back(clip);
   ok(copy.mediaFrames()==500&&check.mediaFrames()==500&&clip.audio->archiveHash.length()==64,"Checksum follows a copied recording and duplicate clips share storage");
   auto wav=again.getSiblingFile("Audio").getChildFile(clip.audio->key+".wav");
   auto original=SHA256(again).toHexString();
   require(wav.appendText("damaged"),"Cannot prepare media test");
   reject([&]{SessionIO::read(again);},"Changed WAV is rejected during reopen");
   reject([&]{SessionIO::write(again,copy);},"Changed WAV prevents replacing last good project");
   ok(SHA256(again).toHexString()==original,"Failed media transaction keeps the original project bytes");
   t->take.prepare(id,true,48000,0,false,193);t->send({Action::record});t->send({Action::play});
   t->process(nullptr,0,nullptr,0,(int)s.frame(s.bar(),48000));
   t->process(input.getArrayOfReadPointers(),1,nullptr,0,500);
   ok(t->take.used==193&&t->take.full&&t->done,"Capture honors the remaining song media budget");
  }
  {
   Song s;s.limit=false;s.master=0;
   auto a=make_shared<Audio>();a->b.setSize(2,48000);a->b.clear();
   for(int i=0;i<48000;++i)for(int ch=0;ch<2;++ch)a->b.setSample(ch,i,.25f);
   auto& b=s.add(wave);b.db=0;s.region(b,0,s.bpm/60,"Tone").audio=a;
   auto k=make_shared<Audio>();k->b.setSize(2,48000);k->b.clear();for(int c=0;c<2;++c)for(int i=2048;i<4608;++i)k->b.setSample(c,i,.85f);
   auto& key=s.add(wave);key.ghost=true;s.region(key,0,s.bpm/60,"Trigger").audio=k;
   s.tracks[0].side=key.id;s.tracks[0].keyGain=24;s.tracks[0].relMs=42;
   auto r=make_unique<Renderer>(s,48000);float early=0,dip=0,after=0;
   for(int i=0;i<180;++i){r->render(i*256,256,true);auto v=r->mix.getSample(0,140);if(i==3)early=v;if(i==12)dip=v;if(i==178)after=v;}
   ok(r->lag==96&&early>.24f&&dip<.04f&&after>.215f,"Granite isolation and recovery "+number(early,4)+" -> "+number(dip,4)+" -> "+number(after,4)+" with 96 sample alignment");
   s.tracks[0].mute=true;r=make_unique<Renderer>(s,48000);
   float leak=0;for(int i=0;i<24;++i){r->render(i*256,256,true);leak=std::max(leak,r->mix.getMagnitude(0,256));}
   ok(leak==0,"No external key in master");
   s.tracks[0].mute=false;s.tracks[0].side=0;s.limit=true;s.drive=22;s.ceiling=-3;
   r=make_unique<Renderer>(s,48000);float peak=0;
   for(int i=0;i<96;++i){r->render(i*256,256,true);peak=std::max(peak,r->mix.getMagnitude(0,256));}
   ok(peak>.5&&peak<.71,"Master sample ceiling with overload "+number(toDb(peak),3)+" dBFS");
  }
  {
   auto path=dir.getChildFile("input.vtxsong"),backup=dir.getChildFile("Backups");
   backup.createDirectory();auto copy=backup.getChildFile("older-take.vtxbackup");require(path.copyFileTo(copy),"Backup copy failed");
   ok(SessionIO::read(copy).tracks.front().clips.front().audio->b.getNumSamples()==500,"Backup locates original project audio");
  }
  {
   auto arpRun=[&](int size){
    auto t=make_unique<Transport>();Song s;s.bpm=120;int id=s.add(keys).id;t->publish(make_unique<Renderer>(s,48000));
    t->division=8;t->gate=.5f;t->swing=.25f;t->take.prepare(id,false,48000);
    t->send({Action::play});t->send({Action::record});
    for(int n:harmony(62,0,false,4,0))t->send({Action::arpNote,id,n,.8f});
    for(int i=0;i<48000;i+=size)t->process(nullptr,0,nullptr,0,std::min(size,48000-i));
    t->send({Action::stop});t->process(nullptr,0,nullptr,0,1);t->take.put(s);s.validate();
    return s.tracks.front().clips.front().notes;
   };
   auto a=arpRun(137),b=arpRun(1024);ok(a.size()==4&&b.size()==4,"Four generated arpeggio notes printed once");
   int k=0;
   for(auto n:a){
    ok(n.pitch==std::array<int,4>{62,65,69,72}[k]&&n.pitch==b[k].pitch&&n.at==b[k].at&&n.len==b[k].len&&n.at==std::array<double,4>{0,.625,1,1.625}[k]&&n.len==(k%2?.1875:.3125),"Sample-clock swing and gate at step "+String(k+1));++k;
   }
  }
  {
   Song s;s.limit=false;s.master=0;auto& t=s.add(keys);s.note(s.region(t,0,4,"Hold"),64,0,3);auto voice=make_unique<Transport>();
   voice->publish(make_unique<Renderer>(s,48000));voice->send({Action::play});voice->process(nullptr,0,nullptr,0,8192);
   s.tracks.front().db=-7;voice->publish(make_unique<Renderer>(s,48000));voice->process(nullptr,0,nullptr,0,512);
   ok(voice->newest->peakL>.001,"No lost held voice after fader edit");
  }
  {
   Song s;s.limit=false;s.master=0;auto& t=s.add(keys);t.db=0;s.note(s.region(t,0,4,"Pulse"),60,0,3);
   auto& g=s.add(group);g.db=0;s.tracks[0].sendBus=g.id;s.tracks[0].sendDb=0;
   auto loud=[&](){
    auto r=make_unique<Renderer>(s,48000);float level=0;
    for(int i=0;i<12;++i){r->render(i*256,256,true);level=std::max(level,r->mix.getMagnitude(0,256));}return level;
   };
   auto both=loud();s.tracks[1].mute=true;auto dry=loud();
   ok(dry>.01&&std::abs(both-dry*2)<.00001,"Send and direct path sum once each");
   s.tracks[1].mute=false;s.tracks[1].solo=true;ok(std::abs(loud()-dry)<.00001,"Soloed return keeps source without direct output");
   s.tracks[0].db=-72;ok(loud()==0,"Post fader send follows gain");
   s.tracks[0].preSend=true;ok(std::abs(loud()-dry)<.00001,"Pre fader send remains audible");
   s.tracks[0].db=0;s.tracks[1].solo=false;s.tracks[1].polarity=true;ok(loud()<.000001,"Inverted unity return nulls precisely");
   s.tracks[0].sendBus=0;s.tracks[0].parent=s.tracks[1].id;s.tracks[1].mute=true;ok(loud()==0,"Muted processing folder mutes members");
  }
  {
   int passes=0;auto path=dir.getChildFile("effect-recall.vtxsong");
   for(auto& item:bank){
    Song s;auto& t=s.add(lead);s.note(s.region(t,0,4,"Pluck"),57,0,.5);
    auto p=create(item.name,{},48000,true,{});if(p->count()>0)p->write(0,.46f);
    auto state=p->state();t.inserts.push_back({item.name,state,false,s.next++});
    SessionIO::write(path,s);auto reopened=SessionIO::read(path);
    auto r=make_unique<Renderer>(reopened,48000,Catalog{},true);auto& proc=*r->strips[0]->fx.fx[0];
    require(p->count()==proc.count(),"Parameter count changed");
    for(int i=0;i<p->count();++i)require(std::abs(p->read(i)-proc.read(i))<.00001f,"Parameter mismatch "+String(item.name));
    for(int j=0;j<10;++j){r->render(j*256,256,true);auto& buf=r->strips[0]->post;
     for(int ch=0;ch<2;++ch)for(int k=0;k<256;++k)require(std::isfinite(buf.getSample(ch,k)),"Nonfinite "+String(item.name));
    }
    ++passes;
   }
   ok(passes==100,"100 effects independently restored and run through the song renderer");
  }
  {
   Song s;s.master=0;s.limit=false;
   auto& l=s.add(keys);l.pan=-.4f;s.note(s.region(l,0,8,"Left"),60,0,7);
   auto& r=s.add(pad);r.pan=.4f;s.note(s.region(r,0,8,"Right"),67,0,7);
   std::atomic<bool> abort{false};std::atomic<float> progress{0};
   auto fileA=dir.getChildFile("L.wav"),fileB=dir.getChildFile("R.wav"),mix=dir.getChildFile("sum.wav");
   auto engine=make_unique<Renderer>(s,44100);renderStems(*engine,{{s.tracks[0].id,fileA},{s.tracks[1].id,fileB}},1.,4.,0.,abort,progress);
   auto a=readSound(fileA),b=readSound(fileB);
   engine=make_unique<Renderer>(s,44100);bounce(*engine,mix,4.,0.,nullptr,nullptr,32,1.);
   auto added=readSound(mix);float err=0;
   for(int i=0;i<a->b.getNumSamples();++i)for(int ch=0;ch<2;++ch)err=std::max(err,std::abs(a->b.getSample(ch,i)+b->b.getSample(ch,i)-added->b.getSample(ch,i)));
   ok(progress==1.f&&err<.000001&&a->b.getNumSamples()==s.frame(4,44100),"Two aligned float stems sum to reference with cycle preroll");
   engine=make_unique<Renderer>(s,44100);auto f=dir.getChildFile("mix.flac");bounce(*engine,f,1.,0.);
   ok(readSound(f)->b.getMagnitude(0,5000)>.01,"FLAC render decodes");
   engine=make_unique<Renderer>(s,44100);auto target=dir.getChildFile("pcm.wav");bounce(*engine,target,1.,0.,nullptr,nullptr,16);
   ok(readSound(target)->b.getNumSamples()==s.frame(1,44100),"16 bit PCM length");
   auto hash=SHA256(target);abort=true;
   reject([&]{bounce(*engine,target,1.,0.,nullptr,&abort);},"Abort rendering");
   ok(SHA256(target)==hash,"Cancelled export preserves destination");
  }
  {
   std::set<String> hashes;
   for(auto& patch:patches){
    auto s=Song{};auto& t=s.add(keys);t.loadPatch(patch);s.note(s.region(t,0,4,"Tone"),57,0,1);
    auto f=dir.getChildFile("sound.vtxsound");SessionIO::write(f,s);auto loaded=SessionIO::read(f);
    require(loaded.tracks[0].patchName==patch.name,"Patch name lost");
    auto r=make_unique<Renderer>(loaded,48000);MemoryOutputStream audio;
    float peak=0;for(int j=0;j<52;++j){r->render(j*256,256,true);auto* b=r->mix.getReadPointer(0);audio.write(b,sizeof(float)*256);peak=std::max(peak,r->mix.getMagnitude(0,256));}
    require(peak>.001&&peak<1,"Patch output "+String(patch.name));
    hashes.insert(SHA256(audio.getData(),audio.getDataSize()).toHexString());
   }
   ok(hashes.size()==std::size(patches),"24 original patches, distinct non-silent test renders after reopen");
  }
  {
   Song s;s.bpm=120;auto id=s.add(wave).id;
   auto a=make_shared<Audio>();a->b.setSize(2,144000);a->b.clear();s.region(s.tracks[0],2,6,"Three seconds").audio=a;
   s.setSection({1,60,7,8});s.setSection({3,150,3,4});
   ok(s.frame(5,48000)==144000&&s.frame(11,48000)==432000&&s.startOf(4)==14,"Tempo and meter integration across two sections");
   ok(s.beatAt(432000+19200,48000)==12&&s.atFrame(432000,48000).num==3,"Inverse beat mapping and exact downbeat transition");
   ok(s.tracks[0].clips[0].end()==6&&s.duration(s.tracks[0].clips.front())==3,"Preserve recorded duration across tempo events");
   auto f=dir.getChildFile("tempo.vtxsong");SessionIO::write(f,s);auto seen=SessionIO::read(f);ok(seen.frame(12,48000)==451200,"Reopen conductor events");
   auto t=make_unique<Transport>();t->publish(make_unique<Renderer>(s,48000));t->go(4);t->take.prepare(id,true,48000);t->send({Action::record});t->process(nullptr,0,nullptr,0,167999);
   ok(t->lead==1&&t->beat==4,"One local 7/8 measure at 60 BPM before the punch");
   t->process(nullptr,0,nullptr,0,1);ok(t->state==2,"Punch begins at local measure boundary");
   t->send({Action::stop});t->process(nullptr,0,nullptr,0,64);
   reject([&]{s.setSection({3,0,4,4});},"Reject zero tempo in timeline");
  }
  {
   Song kitSession;auto& t=kitSession.add(kit);auto& c=kitSession.region(t,0,4,"Kit");
   for(int i=0;i<16;++i)kitSession.note(c,36+i,.25*i,.19f);
   auto r=make_unique<Renderer>(kitSession,48000);
   auto path=dir.getChildFile("kit.wav");bounce(*r,path,4,0);
   auto drums=readSound(path);
   bool present=true;for(int i=0;i<16;++i)present&=drums->b.getMagnitude(i*7500,7500)>.001f;
   ok(present,"All 16 pads have output in the step render");
   t.pads[0]=drums;t.padNames[0]="Custom";auto snapshot=dir.getChildFile("kit.vtxsong");
   SessionIO::write(snapshot,kitSession);auto recovered=SessionIO::read(snapshot);
   ok(recovered.tracks[0].pads[0]&&recovered.tracks[0].pads[0]->b.getNumSamples()==kitSession.frame(4,48000)&&std::abs(recovered.tracks[0].pads[0]->seconds()-2.5)<.000001,"Custom pad media and duration survive project reopen");
  }
  {
   Song s;auto& t=s.add(pad);auto& c=s.region(t,0,4,"Split chord");s.note(c,69,0,3);
   auto old=make_unique<Renderer>(s,48000);s.split(t,c.id,1.);auto split=make_unique<Renderer>(s,48000);
   float difference=0;for(int i=0;i<440;++i){old->render(i*256,256,true);split->render(i*256,256,true);
    for(int j=0;j<256;++j)difference=std::max(difference,std::abs(old->mix.getSample(0,j)-split->mix.getSample(0,j)));}
   ok(difference==0,"MIDI split preserves held attack and release");
   auto mid=dir.getChildFile("legato.mid");writeMidi(s,mid);Song imported;importMidi(imported,mid,0);
   const auto& played=imported.tracks[0].clips[0].notes;
   ok(played.size()==1&&played.front().len==3,"MIDI export reassembles a contiguous split note");
   t.clips.back().at+=1;auto separated=make_unique<Renderer>(s,48000);
   ok(separated->strips[0]->events.size()==4,"Separated split notes regain independent attacks");
  }
  auto rendered=dir.getChildFile("Violet Hours.wav");
  auto render=make_unique<Renderer>(restored,48000,Catalog{},true);int lag=render->lag;
  bounce(*render,rendered,restored.length());auto decoded=readSound(rendered);
  ok(decoded->b.getMagnitude(0,decoded->b.getNumSamples())>.08f&&decoded->b.getNumSamples()==restored.frame(32,48000)+60000,"8 bars plus tail, aligned 24 bit stereo WAV");
  auto playback=make_unique<Transport>();playback->loop=false;playback->publish(make_unique<Renderer>(d.song,48000));playback->send({Action::play});
  float err=0;Buffer test(2,137);for(int pos=0;pos<140000;pos+=137){
   playback->process(nullptr,0,test.getArrayOfWritePointers(),2,137);
   for(int i=0;i<137;++i)if(pos+i>=lag)for(int ch=0;ch<2;++ch)err=std::max(err,std::abs(decoded->b.getSample(ch,pos+i-lag)-test.getSample(ch,i)));
  }
  ok(err<.000003f,"Decoded bounce vs 137-frame stream, max error "+number(err,9)+" lag "+String(lag));
  for(int i=0;i<15;++i){playback->publish(make_unique<Renderer>(d.song,48000));playback->process(nullptr,0,nullptr,0,128);playback->collect();}
  ok(playback->running&&playback->beat>0,"15 graph exchanges while playing");
  log.appendText(String(total)+" assertions passed\n");
 }
};
inline int verifyStudio(const File& dir){
 Checks test(dir);try{test.run();return test.total<30?3:0;}catch(const std::exception& e){test.log.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
}
