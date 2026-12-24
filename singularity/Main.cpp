#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include "Checks.hpp"
class VortexLab final:public juce::JUCEApplication {
public:
    const juce::String getApplicationName()override{return "Vortex";}
    const juce::String getApplicationVersion()override{return "Singularity Study 1";}
    void initialise(const juce::String& args)override{
        auto dir=juce::File::getSpecialLocation(juce::File::currentExecutableFile).getSiblingFile("Listening");
        setApplicationReturnValue(sg::verify(dir,args=="--reopen")?0:1);quit();
    }
    void shutdown()override{}
};
START_JUCE_APPLICATION(VortexLab)
