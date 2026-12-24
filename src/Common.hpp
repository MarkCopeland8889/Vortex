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
// Literal diagnostics need no heap allocation when validation succeeds.
template<size_t N> inline void require(bool valid,const char (&message)[N]){if(!valid)throw std::runtime_error(message);}
inline void require(bool valid, String message){if(!valid) throw std::runtime_error(message.toStdString());}
inline String number(double x,int decimals=1){return String(x,decimals);}
inline File executable(){return File::getSpecialLocation(File::currentExecutableFile);}
inline File bankPath(){
 auto d=executable().getParentDirectory();
 return d.getChildFile("Airwindows").isDirectory()? d.getChildFile("Airwindows"):d.getSiblingFile("Airwindows");
}
inline File dataRoot(){return executable().getParentDirectory().getChildFile("StudioData");}
inline File previousData(File current=dataRoot()){
 return current.getParentDirectory().getSiblingFile("Vortex-0.4.0").getChildFile("StudioData");
}
inline bool previousSong(const File& f,File old=previousData()){
 if(f.isAChildOf(old))return true;
 auto index=old.getChildFile("Recent.txt");
 if(!index.existsAsFile()||index.isSymbolicLink()||index.getSize()>1048576)return false;
 StringArray entries;entries.addLines(index.loadFileAsString());return entries.contains(f.getFullPathName(),true);
}
inline void recentSongs(File root,vector<File>& dest){
 if(!root.isDirectory()||root.isSymbolicLink()||root.getParentDirectory().isSymbolicLink())return;
 auto add=[&](File f){if(f.existsAsFile()&&!f.isSymbolicLink()&&std::find(dest.begin(),dest.end(),f)==dest.end())dest.push_back(f);};
 auto scan=[&](File parent){for(auto f:parent.findChildFiles(File::findFiles,false,"*.vtxsong"))add(f);};
 for(auto name:{"Projects","Recovery"}){
  auto dir=root.getChildFile(name);if(!dir.isDirectory()||dir.isSymbolicLink())continue;
  scan(dir);for(auto sub:dir.findChildFiles(File::findDirectories,false))if(!sub.isSymbolicLink())scan(sub);
 }
 auto index=root.getChildFile("Recent.txt");
 if(index.existsAsFile()&&!index.isSymbolicLink()&&index.getSize()<1048576){
  StringArray entries;entries.addLines(index.loadFileAsString());
  for(auto v:entries)if(File::isAbsolutePath(v)&&v.endsWithIgnoreCase(".vtxsong"))add(File(v));
 }
}
inline float toGain(float db){return db<=-72 ? 0.f:std::pow(10.f,db*.05f);}
inline float toDb(float x){return 20*std::log10(std::max(1.e-5f,x));}
inline bool finite(double v,double lo,double hi){return std::isfinite(v)&&v>=lo&&v<=hi;}
inline String noteName(int n){return MidiMessage::getMidiNoteName(n,true,true,4);}
}
