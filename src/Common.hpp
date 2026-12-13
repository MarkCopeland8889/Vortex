#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <thread>
#include <optional>
#include <deque>
#include <unordered_map>
#include <juce_cryptography/juce_cryptography.h>
#include <memory>
#include <numbers>
#include <set>
#include <stdexcept>
#include <vector>
#include "../third_party/granite/plugins/Granite/GraniteEngine.hpp"
namespace va {
using namespace juce;
using std::vector;
using std::unique_ptr;
using std::make_unique;
using std::shared_ptr;
using std::make_shared;
using Id = int;
using Frame = int64_t;
using Buffer = AudioBuffer<float>;
constexpr int block = 256, maxTracks=72;
constexpr double tau = 2 * std::numbers::pi;
inline void require(bool valid, String message){if(!valid) throw std::runtime_error(message.toStdString());}
inline String number(double x,int decimals=1){return String(x,decimals);}
inline File executable(){return File::getSpecialLocation(File::currentExecutableFile);}
inline File bankPath(){
 auto d=executable().getParentDirectory();
 return d.getChildFile("Airwindows").isDirectory()? d.getChildFile("Airwindows"):d.getSiblingFile("Airwindows");
}
inline File dataRoot(){return executable().getParentDirectory().getChildFile("StudioData");}
inline float toGain(float db){return db<=-72 ? 0.f:std::pow(10.f,db*.05f);}
inline float toDb(float x){return 20*std::log10(std::max(1.e-5f,x));}
inline bool finite(double v,double lo,double hi){return std::isfinite(v)&&v>=lo&&v<=hi;}
inline String noteName(int n){return MidiMessage::getMidiNoteName(n,true,true,4);}
inline StringArray bankNames(){
 StringArray a;
 for(auto f:bankPath().findChildFiles(File::findFiles,false,"*64.dll"))
    a.add(f.getFileNameWithoutExtension().dropLastCharacters(2));
 a.sortNatural();return a;
}
inline String category(const String& s) {
 if(String(" Galactic Verbity Chamber MatrixVerb Infinity PocketVerbs kPlate140 kCathedral kChamberAR kWoodRoom ").contains(" "+s+" ")) return "Space";
 if(String(" TapeDelay PurestEcho ADT PitchDelay Doublelay Echojam SampleDelay StarChild NonlinearSpace MV ").contains(" "+s+" ")) return "Delay";
 if(String(" Chorus ChorusEnsemble StereoDoubler Flutter Tremolo AutoPan Vibrato RingModulator PhaseNudge GalacticVibe ").contains(" "+s+" ")) return "Modulation";
 if(String(" ButterComp2 Pressure5 Logical4 VariMu Thunder Pop Pyewacket Surge BlockParty PurestSquish ").contains(" "+s+" ")) return "Dynamics";
 if(String(" Baxandall Air3 Parametric EQ FatEQ ToneSlant MackEQ ResEQ Capacitor2 PearEQ ").contains(" "+s+" ")) return "Tone";
 if(String(" Highpass2 Lowpass2 ZBandpass ZNotch XRegion YHighpass Isolator2 Infrasonic Ultrasonic Hermepass ").contains(" "+s+" ")) return "Filters";
 if(String(" ToTape6 FromTape IronOxide5 ChromeOxide TapeBias TapeDust TapeFat TapeHack2 ToVinyl4 DrumSlam ").contains(" "+s+" ")) return "Tape";
 if(String(" PurestDrive Density Spiral2 Fracture Tube2 HardVacuum Mojo BassDrive BigAmp GrindAmp ").contains(" "+s+" ")) return "Drive";
 if(String(" Console7Channel Console7Buss Channel9 BussColors4 CStrip2 MidSide Wider StereoFX PurestGain BitDualPan ").contains(" "+s+" ")) return "Mix";
 if(String(" DeBess DeHiss SoftGate Gatelope DeRez3 BitGlitter ADClip8 ClipOnly2 Mastering Monitoring ").contains(" "+s+" ")) return "Finish";
 return {};
}
}
