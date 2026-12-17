#pragma once
#include "../src/Studio.hpp"
namespace va {
inline int checkLibrary(File dir){
 dir.createDirectory();auto log=dir.getChildFile("library.txt");log.replaceWithText("Vortex 0.3.1 library and audition test\n");
 int passed=0;
 try{
  auto app=make_unique<Studio>(true);auto& ui=*app;auto& pane=ui.shelf;auto& audio=ui.engine.audition;
  auto check=[&](bool yes,String label){require(yes,label+" / "+audio.error()+" / "+pane.notice);log.appendText("PASS "+label+"\n");++passed;};
  auto work=dir.getNonexistentChildFile("Preview fixtures","");auto folder=work.getChildFile("Kits and loops");folder.createDirectory();
  auto sub=folder.getChildFile("Drum hits");sub.createDirectory();auto config=work.getChildFile("Settings");
  pane.preferences=LibraryPrefs(config);
  auto sample=[&](String name,float level){
   auto path=folder.getChildFile(name);auto writer=soundWriter(path,44100,24,path.hasFileExtension("flac"));
   Buffer b(2,88200);
   for(int k=0;k<2;++k)for(int i=0;i<b.getNumSamples();++i)b.setSample(k,i,level*float(std::sin(tau*i/100)));
   require(writer->writeFromAudioSampleBuffer(b,0,b.getNumSamples()),"Create fixture");return path;
  };
  auto wav=sample("A long tone.wav",.45f),flac=sample("B quiet tone.flac",.08f);
  auto broken=folder.getChildFile("Unreadable.wav");broken.replaceWithText("test");
  writeMidi(example(),folder.getChildFile("Chords.mid"));
  auto pump=[&](){
   Buffer b(2,256);ui.engine.process(nullptr,0,b.getArrayOfWritePointers(),2,256);ui.engine.collect();
   return b.getMagnitude(0,256);
  };
  auto wait=[&](auto f,double timeout=10000.){
   auto end=Time::getMillisecondCounterHiRes()+timeout;
   do{pane.tick();if(f())return true;Thread::sleep(3);}while(Time::getMillisecondCounterHiRes()<end);
   return false;
  };
  auto loaded=[&]{return wait([&]{return !pane.waiting;});};
  auto hear=[&](float floor=.00001f){return wait([&]{return pump()>floor;});};
  auto draw=[&]{auto image=pane.createComponentSnapshot(pane.getLocalBounds());require(image.isValid(),"Cannot draw pane");};
  auto click=[&](juce::Point<int> where){
   auto pt=where.toFloat();auto time=Time::getCurrentTime();
   auto event=[&](bool down){return MouseEvent(Desktop::getInstance().getMainMouseSource(),pt,ModifierKeys(down?ModifierKeys::leftButtonModifier:0),1,0,0,0,0,&pane,&pane,time,pt,time,1,false);};
   pane.mouseDown(event(true));pane.mouseUp(event(false));
  };
  auto tap=[&](String tip){
   draw();for(auto& h:pane.targets)if(h.tip==tip){auto at=h.area.getCentre();click(at);return;}
   throw std::runtime_error("Control missing: "+tip.toStdString());
  };
  auto tapRow=[&](int i){draw();click({58,pane.listArea().getY()+i*32+14});};
  Song song;auto id=song.add(keys,"Preview test").id;auto rec=song.add(wave,"Record mix").id;
  ui.activate(song);pump();ui.showLibrary(true);draw();
  check(pane.tab==LibraryPane::files&&pane.visible.size()>=938&&pane.location.getText()=="Sound library","Files opens on the complete sound library");
  auto revision=ui.doc.revision;
  tapRow(0);check(hear()&&ui.doc.revision==revision&&!ui.engine.running,"A sound preset produces real output without changing the song or transport");
  tap("AI");check(pane.tab==LibraryPane::ai&&!audio.active()&&pump()==0&&!pane.location.isVisible(),"AI placeholder stops audition and hides file inputs");
  tap("Files");
  pane.filter.setText("1st-violin-SEC-PERF-staccato",false);pane.refilter();
  check(!pane.visible.empty()&&pane.visible.size()<12,"Search filters the catalog");
  tapRow(0);check(hear(),"SFZ articulation previews on click");
  pane.openAddress(folder.getFullPathName());check(loaded()&&pane.entries.size()==5&&pane.entries[0].folder,"Folder path lists one level with directories first");
  tap("Pin folder");check(LibraryPrefs(config).pinned(folder),"Pin persists in the private library settings");
  tapRow(0);check(loaded()&&pane.current.path==sub,"Single click enters nested directory");
  tap("Up / This PC");check(loaded()&&pane.current.path==folder,"Up returns to parent");
  tap("Back");check(loaded()&&pane.current.path==sub,"Folder history back");
  tap("Forward");check(loaded()&&pane.current.path==folder,"Folder history forward");
  tap("Sound library");tap(folder.getFullPathName());check(loaded()&&pane.current.path==folder,"Pinned shortcut reopens the folder");
  tap(wav.getFullPathName());check(hear(.26f)&&ui.doc.revision==revision,"44.1 kHz WAV plays through a 48 kHz monitor without import");
  tap(flac.getFullPathName());
  float peak=0;bool heard=wait([&]{peak=pump();return peak>.02f;});
  check(heard&&peak<.07f,"FLAC replaces the WAV without stale audio");
  click({64,pane.listArea().getBottom()-12});check(!audio.active()&&pump()==0,"Empty space immediately stops preview");
  tap(folder.getChildFile("Chords.mid").getFullPathName());check(hear(),"MIDI file previews through an independent instrument");
  tap(broken.getFullPathName());check(wait([&]{pump();return !audio.active();})&&audio.error().isNotEmpty()&&pump()==0,"Invalid audio leaves no stale playback");
  for(int k=0;k<24;k++){pane.choose(k%2?1:2);pane.stop();}
  check(pump()==0,"Cancelled requests stay silent across fast selections");
  ui.engine.send({Action::play});pump();ui.engine.take.prepare(rec,true,48000,-1,false,96000);ui.engine.send({Action::record});
  tap(wav.getFullPathName());check(hear(.2f),"Preview remains audible during playback and recording");
  check(ui.engine.take.used>0&&ui.engine.take.sound.getMagnitude(0,int(ui.engine.take.used))==0&&ui.engine.live->mix.getMagnitude(0,256)==0,
    "Monitor audio stays out of master mix, export source and captured mix");
  ui.showLibrary(false);check(pump()==0&&ui.engine.running&&!audio.active(),"Closing Library stops only preview");
  ui.engine.send({Action::stop});pump();ui.engine.done=false;
  ui.showLibrary(true);tap("Sound library");tapRow(0);tap("Replace sound");pump();
  check(ui.song.track(id)->sound==bankSound&&ui.doc.revision==revision+1,"Replace sound is a separate undoable action");
  ui.undo(false);pump();
  tap(folder.getFullPathName());require(loaded(),"Folder");tap(wav.getFullPathName());tap("Import");pump();
  check(ui.tr()&&ui.tr()->sound==wave&&ui.region()&&ui.region()->audio&&!audio.active(),"Explicit audio import is still available");
  ui.undo(false);pump();
  pane.go({Place::directory,sub});pane.go({Place::directory,folder});pane.go({});
  Thread::sleep(20);pane.tick();check(pane.visible.size()>=938,"A slow folder cannot overwrite newer navigation");
  tap("Browser");check(pane.tab==LibraryPane::browser&&pane.address.isVisible()&&pane.requestedUrl=="https://splice.com/","Browser starts on Splice");
  tap("https://freesound.org/");check(pane.requestedUrl=="https://freesound.org/","Bookmark click changes the page request");
  pane.visit("example.com");tap("Bookmark this page");
  check(LibraryPrefs(config).bookmarked("https://example.com"),"Saved custom bookmark survives a reload");
  tap("Remove bookmark");check(!LibraryPrefs(config).bookmarked("https://example.com"),"Removing the bookmark persists");
  check(siteFor("snare hits").contains("search?q=")&&siteFor("javascript:alert(0)").isEmpty()&&siteFor("file:///C:/").isEmpty(),"Search and restricted scheme handling");
  tap("Expand");check(pane.getWidth()==ui.getWidth(),"Expanded web area");tap("Restore");
  tap("Close Library");ui.showLibrary(true);check(pane.tab==LibraryPane::files,"Reopening returns to Files");
  log.appendText(String(passed)+" library checks passed\n");return 0;
 }catch(const std::exception& e){log.appendText("FAIL "+String::fromUTF8(e.what())+"\n");return 1;}
}
}
