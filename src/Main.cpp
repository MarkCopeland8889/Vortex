#include "../tests/Host.hpp"
using namespace va;
class StudioApp final:public juce::JUCEApplication {
public:
 const juce::String getApplicationName()override{return "Vortex Astra";}
 const juce::String getApplicationVersion()override{return "0.1.0";}
 void initialise(const juce::String&)override{
  auto a=getCommandLineParameterArray();
  if(a[0]=="--probe"){setApplicationReturnValue(probe(File(a[1]),File(a[2])));quit();return;}
  if(a[0]=="--host"){setApplicationReturnValue(verifyPlugins(File(a[1]),a[2],File(a[3])));quit();return;}
  quit();
 }
 void shutdown()override{}
};
START_JUCE_APPLICATION(StudioApp)
