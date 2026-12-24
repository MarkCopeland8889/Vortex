#include "Panel.hpp"
#include "Checks.hpp"
#include "Listening.hpp"
namespace sg {
bool interfaceCheck(j::File dir){
    dir.createDirectory();Str log;
    try{
        check(pitchLabel(60)=="C4" && pitchLabel(67)=="G4");
        log+="PASS middle C is C4 and same-pitch test shows G4\n";
        auto app=std::make_unique<Panel>(dir,false);
        auto& panel=*app;
        for(int i=0;i<7;++i){
            panel.page=i;auto image=panel.createComponentSnapshot(panel.getLocalBounds());
            check(image.isValid() && panel.areas.size()>45);
            auto file=dir.getChildFile("Page"+Str(i+1)+".png");j::FileOutputStream output(file);
            check(output.openedOk());output.setPosition(0);output.truncate();
            check(j::PNGImageFormat().writeImageToStream(image,output));
            log+="Painted page "+Str(i+1)+" with "+Str(panel.areas.size())+" controls\n";
        }
        for(int i=0;i<2;++i){
            panel.page=4+i;panel.morphPage=panel.patternPage=true;
            auto image=panel.createComponentSnapshot(panel.getLocalBounds());check(image.isValid());
            auto file=dir.getChildFile(i?"Arpeggio.png":"Morph.png");j::FileOutputStream out(file);
            check(out.openedOk());out.setPosition(0);out.truncate();check(j::PNGImageFormat().writeImageToStream(image,out));
            panel.morphPage=panel.patternPage=false;
        }
        panel.page=1;
        for(int i=0;i<8;++i){
            panel.p().slot[0].kind=i;auto image=panel.createComponentSnapshot(panel.getLocalBounds());check(image.isValid());
        }
        panel.chooseSound(0);
        panel.building=true;panel.recipe="warm wide pad";panel.planRecipe();
        check(panel.proposal && panel.proposal->peak>0 && panel.state.sound.name=="Felt and Glass");
        {
            auto image=panel.createComponentSnapshot(panel.getLocalBounds());
            j::FileOutputStream out(dir.getChildFile("Build.png"));
            check(out.openedOk());out.setPosition(0);out.truncate();check(j::PNGImageFormat().writeImageToStream(image,out));
        }
        panel.endRecipe(false);check(panel.state.sound.name=="Felt and Glass");
        panel.building=true;panel.recipe="dry wet bass";panel.planRecipe();
        check(!panel.proposal && panel.recipeError.isNotEmpty());panel.recipe="bright short bell";panel.planRecipe();
        check(panel.proposal && panel.proposal->peak>0);panel.endRecipe(true);check(panel.p().slot[0].kind==Operators);
        panel.changeTime(false);check(panel.state.sound.name=="Felt and Glass");
        auto locked=panel.state.sound;locked.locks=1;
        auto edited=design(locked,0,"soft wide");
        check(edited.error.isEmpty() && edited.candidate.patch.slot[0].level==locked.patch.slot[0].level);
        log+="PASS local vocabulary, audible preview, refusal of conflicting words, cancel, source lock and undo\n";
        panel.refreshPersonal();
        panel.reuse(dir.getChildFile("Arpeggio.vsg"));
        if(dir.getChildFile("Arpeggio.vsg").existsAsFile())check(panel.state.song.count==30 && panel.state.sound.defined==15);
        panel.chooseSound(0);
        panel.playing['A']=123;panel.stop();check(!panel.mayStrike('A',true));
        check(!panel.mayStrike('A',false));check(panel.mayStrike('A',true));
        log+="PASS panic waits for held typing keys to be released before retriggering\n";
        auto& l=panel.live;l.engine.prepare(48000);
        float buffer[2][256]{};float* ptrs[]={buffer[0],buffer[1]};
        auto block=[&](){l.audioDeviceIOCallbackWithContext(nullptr,0,ptrs,2,256,{});};
        l.send({Command::Record});int c=panel.harmony(0);block();int b=panel.harmony(1);block();
        check(l.active==6 && l.level>0);
        panel.p().macro[1]=.75f;panel.publish();
        l.handleIncomingMidiMessage(nullptr,j::MidiMessage::pitchWheel(2,12288));
        panel.releaseChord(c);block();panel.releaseChord(b);block();
        l.send({Command::Finish});block();check(l.ready && l.capture.count==6);
        panel.timerCallback();check(panel.state.song.count==6 && panel.state.song.notes[2].length==512);
        check(panel.state.song.notes[5].hit.role==Root);
        check(panel.state.song.moves==18 && panel.state.song.motion[16].id==1 && panel.state.song.motion[17].id==23);
        check(saveSession(dir.getChildFile("Performance.vsg"),panel.state));
        check(loadSession(dir.getChildFile("Performance.vsg"),panel.state));
        check(panel.state.song.moves==18 && panel.state.song.motion[17].frame==512);
        panel.listen();block();block();block();check(l.engine.control(1).bend==.5f);
        log+="PASS macro and channel bend capture, persistence and timed playback\n";
        panel.changeTime(false);check(panel.state.song.count==30);
        panel.changeTime(true);check(panel.state.song.count==6);
        log+="PASS two held chord triggers, recorded releases, undo and redo in simulated output callback\n";
        l.handleIncomingMidiMessage(nullptr,j::MidiMessage::noteOn(2,60,.7f));block();
        l.handleIncomingMidiMessage(nullptr,j::MidiMessage::controllerEvent(2,64,127));block();
        l.handleIncomingMidiMessage(nullptr,j::MidiMessage::noteOff(2,60));block();check(l.active==1);
        l.handleIncomingMidiMessage(nullptr,j::MidiMessage::controllerEvent(2,64,0));for(int i=0;i<140;++i)block();check(!l.active);
        log+="PASS channel 2 MIDI sustain and release in simulated output callback\n";
        dir.getChildFile("editor.txt").replaceWithText(log);return true;
    }catch(...){dir.getChildFile("editor.txt").replaceWithText(log+"Failed\n");return false;}
}
class Window final:public j::DocumentWindow{
public:
    Window(j::File home):j::DocumentWindow("Vortex   /   Singularity listening study",bg,allButtons){
        setUsingNativeTitleBar(true);setContentOwned(new Panel(home,true),true);
        setResizable(true,true);setResizeLimits(826,553,3540,2370);
        auto r=j::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
        float scale=std::min({1.f,(r.getWidth()-60.f)/Panel::W,(r.getHeight()-90.f)/Panel::H});
        centreWithSize(int(Panel::W*scale),int(Panel::H*scale));setVisible(true);
        getContentComponent()->grabKeyboardFocus();
    }
    void closeButtonPressed()override{j::JUCEApplication::getInstance()->systemRequestedQuit();}
};
}
class VortexLab final:public juce::JUCEApplication{
    std::unique_ptr<sg::Window> window;
public:
    const juce::String getApplicationName()override{return "Vortex";}
    const juce::String getApplicationVersion()override{return "Singularity Study 1";}
    void initialise(const juce::String& args)override{
        auto folder=juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory();
        auto dir=folder.getChildFile("Listening");
        if(args=="--reel"){setApplicationReturnValue(sg::listeningReel(dir)?0:1);quit();return;}
        if(args=="--check"||args=="--reopen"||args=="--editor"){
            bool ok=args=="--editor"?sg::interfaceCheck(dir):sg::verify(dir,args=="--reopen");
            setApplicationReturnValue(ok?0:1);quit();return;
        }
        auto local=folder.getChildFile("Sessions");local.createDirectory();window=std::make_unique<sg::Window>(local);
    }
    void shutdown()override{window.reset();}
};
START_JUCE_APPLICATION(VortexLab)
