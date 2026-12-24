#include "../tests/Interface.hpp"
#include "../tests/Studio.hpp"
#include "../tests/Host.hpp"
#include "../tests/NativeSession.hpp"
#include "../tests/Libraries.hpp"
#include "../tests/LiveEditor.hpp"
#include "../tests/Browser.hpp"
#include "../tests/Library.hpp"
#include "../tests/Performance.hpp"
#include "../tests/Recovery.hpp"
#include "../tests/Release04.hpp"
#include "../tests/Release05.hpp"
#include "../tests/Rehearsal.hpp"
#include "../tests/Workload.hpp"
using namespace va;
class MainWindow final:public DocumentWindow {
public:
 MainWindow():DocumentWindow("Vortex",back,allButtons){
  setUsingNativeTitleBar(true);setResizable(true,true);
  setResizeLimits(1024,650,7000,4200);
  auto* app=new Studio();setContentOwned(app,true);
  auto area=Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
  centreWithSize(std::min(1560,area.getWidth()-48),std::min(960,area.getHeight()-58));
  setVisible(true);app->grabKeyboardFocus();
 }
 void closeButtonPressed() override {JUCEApplication::getInstance()->systemRequestedQuit();}
};
class StudioApp final:public JUCEApplication {
 LookAndFeel_V4 theme;
 unique_ptr<MainWindow> window;
public:
 const juce::String getApplicationName()override{return "Vortex";}
 const juce::String getApplicationVersion()override{return "0.5.0";}
 void initialise(const juce::String&)override{
  theme.setColour(PopupMenu::backgroundColourId,panel);theme.setColour(PopupMenu::highlightedBackgroundColourId,violet);
  theme.setColour(PopupMenu::highlightedTextColourId,back);LookAndFeel::setDefaultLookAndFeel(&theme);
  auto a=getCommandLineParameterArray();
  try{
   if(a.size()==3&&(a[0]=="--vital-test"||a[0]=="--vital-reopen")){setApplicationReturnValue(checkVital(File(a[1]),File(a[2]),a[0]=="--vital-reopen"));quit();return;}
   if(a[0]=="--workload"||a[0]=="--endurance"){setApplicationReturnValue(workload(File(a[1]),a[0]=="--endurance"?std::clamp(a[2].getIntValue(),1,30600):0));quit();return;}
   if(a[0]=="--rehearse"||a[0]=="--reopen04"){setApplicationReturnValue(rehearse(File(a[1]),a[0]=="--reopen04"));quit();return;}
   if(a[0]=="--release05"){setApplicationReturnValue(verify05(File(a[1])));quit();return;}
   if(a[0]=="--release-test"){setApplicationReturnValue(verify04(File(a[1])));quit();return;}
   if(a[0]=="--performance-test"){setApplicationReturnValue(verifyPerformance(File(a[1])));quit();return;}
   if(a[0]=="--library-test"){setApplicationReturnValue(checkLibrary(File(a[1])));quit();return;}
   if(a[0]=="--browser-test"||a[0]=="--splice-test"){setApplicationReturnValue(checkBrowser(File(a[1]),a[0]=="--splice-test"));quit();return;}
   if(a[0]=="--live-editor"){setApplicationReturnValue(checkLiveEditor(File(a[1])));quit();return;}
   if(a[0]=="--sounds"){setApplicationReturnValue(checkBanks(File(a[1])));quit();return;}
   if(a[0]=="--stock"){setApplicationReturnValue(checkStock(File(a[1]),a[2].getIntValue()));quit();return;}
   if(a[0]=="--native-session"&&a.size()==4){setApplicationReturnValue(nativeSession(File(a[1]),File(a[2]),File(a[3])));quit();return;}
   if(a[0]=="--probe"){setApplicationReturnValue(probe(File(a[1]),File(a[2])));quit();return;}
   if(a[0]=="--host"){setApplicationReturnValue(verifyPlugins(File(a[1]),a[2],File(a[3])));quit();return;}
   if(a[0]=="--verify"){setApplicationReturnValue(verifyStudio(File(a[1])));quit();return;}
   if(a[0]=="--gui-test"){setApplicationReturnValue(verifyInterface(File(a[1])));quit();return;}
   if(a[0]=="--device-check"){setApplicationReturnValue(verifyDevice(File(a[1])));quit();return;}
   if(a[0]=="--screens"){
    File dir(a[1]);dir.createDirectory();
    auto app=make_unique<Studio>(true);
    auto capture=[&](String name){
     auto image=app->createComponentSnapshot(app->getLocalBounds());
     TemporaryFile tmp(dir.getChildFile(name+".png"));
     {auto stream=tmp.getFile().createOutputStream();require(stream&&PNGImageFormat{}.writeImageToStream(image,*stream),"Preview failed");}
     require(tmp.overwriteTargetFileWithTemporary(),"Preview failed to commit");
    };
    for(int size:{16,24,32,48,64,128,256}){
     Image avatar(Image::ARGB,size,size,true);{Graphics g(avatar);box(g,avatar.getBounds(),back,size*.22f);mark(g,avatar.getBounds().reduced(size/16));}
     TemporaryFile tmp(dir.getChildFile("mark"+String(size)+".png"));
     {auto stream=tmp.getFile().createOutputStream();require(stream&&PNGImageFormat{}.writeImageToStream(avatar,*stream),"Icon failed");}
     require(tmp.overwriteTargetFileWithTemporary(),"Icon write failed");
    }
    capture("Start");app->make(0);capture("Arrange");app->dock=Studio::instrument;capture("Synth");app->dock=Studio::mixer;capture("Mixer");
    app->setSize(1024,650);app->showLibrary(true);app->dock=Studio::instrument;capture("Small");app->dock=Studio::effects;app->masterSelected=true;capture("Master");
    app->showLibrary(false);app->setSize(1366,768);app->make(2);app->loadKit(true);app->bottom=390;app->tr()->padState[0].envelope=true;
    app->tr()->padState[0].curves[0].points={{0,.1f,.66f},{.12,.8f,-.28f},{1,.35f}};capture("Pads");app->doc.dirty=false;
    app->bottom=295;
    app->make(0);app->dock=Studio::instrument;app->synthPage=2;capture("Filter");
    app->setSize(1450,960);app->bottom=400;app->voicing=6;app->gridSize=10;app->buildChords=true;app->inversion=3;app->arp=16;app->setVelocity(94,true);app->setTranspose(2);capture("Voicing");app->setTranspose(0);
    app->song.generator.advanced=true;app->song.generator.keys[60]={{3},{4},{5}};
    app->song.generator.lines={{{1,3,2,4},{4,3,2,1}},{{2,4,3,1}}};app->song.generator.mode=2;
    for(int k=1;k<=3;++k){
     FloatingConsole p(*app,k);p.setSize(1040,540);auto img=p.createComponentSnapshot(p.getLocalBounds());
     TemporaryFile out(dir.getChildFile("Pattern"+String(k)+".png"));
     {auto stream=out.getFile().createOutputStream();require(stream&&PNGImageFormat{}.writeImageToStream(img,*stream),"Pattern preview failed");}
     require(out.overwriteTargetFileWithTemporary(),"Pattern preview failed to commit");
    }
    app->song.generator.advanced=false;
    app->bottom=275;app->automation=true;
    app->edit("Example automation",[](Song& song){
     song.setSection({4,124,4,4});song.setSection({6,98,4,4});
     auto& filter=song.tracks[0].lanes.get("s.tone","Filter cutoff");filter.shape=2;
     filter.points={{0,.23f},{6,.85f},{10,.61f},{12,.75f},{16,.25f},{24,.5f},{30,.76f}};
     song.tracks[1].lanes.get("volume","Volume").points={{0,.68f},{8,.80f},{10,.65f},{14,.8f},{24,.75f}};
    });
    app->targetKeys[app->song.tracks[0].id]="s.tone";capture("Automation");
    app->automation=false;app->dock=Studio::effects;app->masterSelected=true;
    for(auto& [key,xml]:app->catalog)if(parseDesc(xml).name=="Compressor Stereo"){
     app->edit("Insert compressor",[&](Song& song){song.inserts.push_back({key,"",false,song.next++});});capture("Inserts");break;
    }
    app->masterSelected=false;app->dock=Studio::piano;app->bottom=388;app->showLibrary(false);
    app->select(app->song.tracks[0].id,app->song.tracks[0].clips[0].id);
    app->edit("Note edges",[](Song& song){
     auto& c=song.tracks[0].clips[0];c.notes.clear();
     for(int i=0;i<4;++i){
      auto pitches=harmony(55+(i==1?5:i==2?2:0),0,false,4,0,false);
      for(auto pitch:pitches)song.note(c,pitch,i*2.+(i==0?-.5:0),i==3?2.5:1.75);
     }
    });
    app->keyTop=71;app->rollGrid=.5;app->fitRoll();capture("Piano");
    app->setAnchor(8);app->setTool(true);app->setMonitor(1);capture("Edit");app->setMonitor(0);app->setTool(false);app->setAnchor(-1);
    app->bottom=290;app->showLibrary(true);capture("Library");app->shelf.change(LibraryPane::ai);capture("AI");app->showLibrary(false);
    quit();return;
   }
   if(a.size()&&!a[0].endsWithIgnoreCase(".vtxsong")){setApplicationReturnValue(2);quit();return;}
   window=make_unique<MainWindow>();
   if(a.size()){auto* app=static_cast<Studio*>(window->getContentComponent());app->attempt([&]{app->openFile(File(a[0]));});}
  }catch(const std::exception& e){
   if(a.size()<2)AlertWindow::showMessageBox(MessageBoxIconType::WarningIcon,"Vortex",e.what());
   else File(a[1]).getChildFile("failure.txt").replaceWithText(e.what());
   setApplicationReturnValue(1);quit();
  }
 }
 void systemRequestedQuit()override{
  if(auto* modal=Component::getCurrentlyModalComponent()){modal->exitModalState(0);return;}
  if(!window||static_cast<Studio*>(window->getContentComponent())->discard())quit();
 }
 void shutdown()override{window.reset();LookAndFeel::setDefaultLookAndFeel(nullptr);}
};
START_JUCE_APPLICATION(StudioApp)
