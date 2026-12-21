#pragma once
namespace va {
inline void Studio::relink(String from,String to,bool instrument){
 require(!safeMode&&pluginKey(from)&&pluginKey(to)&&installed(catalog,to)&&usedAs(song,from,instrument),"Select the original class in Plug-ins");
 auto d=parseDesc(catalog.at(to));
 auto found=std::find_if(song.plugins.begin(),song.plugins.end(),[&](auto& p){return p.id==from;});
 require(found!=song.plugins.end()&&matches(*found,d)&&d.isInstrument==instrument,"This class does not match the saved plug-in");
 if(auto old=catalog.find(from);old!=catalog.end())require(matches(*found,parseDesc(old->second)),"Original class mismatch");
 edit("Reconnected "+d.name,[&](Song& s){replaceClass(s,from,to);describePlugins(s,catalog);});
 if(missingPlugins())say("Some plug-ins are still offline   /   Repair plug-ins");
}
inline void Studio::repairMenu(){
 require(!recordRequest,"Finish recording first");
 struct Entry{String key,why;bool instrument;};
 vector<Entry> entries;
 StringArray options{safeMode?"Enable plug-ins":"Retry saved plug-ins","Scan or import VST3s...","Reload audio engine and restore full mix"};
 auto append=[&](String track,int slot,String key,bool voice){
  if(!unavailable(slot))return;
  if(entries.empty())options.add("-");
  auto why=engine.newest->unavailable.at(slot);
  entries.push_back({key,why,voice});
  options.add(track+"   /   "+(pluginKey(key)?pluginName(key):key)+"   /   "+(voice?"Instrument":"Insert")+"...");
 };
 for(auto& t:song.tracks){
  append(t.name,t.id,t.sound==bankSound?t.soundFile:t.instrument,true);
  for(auto& fx:t.inserts)append(t.name,fx.id,fx.name,false);
 }
 for(auto& fx:song.inserts)append("Master",fx.id,fx.name,false);
 int i=menu(options);if(i<0)return;
 if(i==0||i==2){enablePlugins(i==2);return;}
 if(i==1){scans();return;}
 if(i<4||i-4>=int(entries.size()))return;
 auto& item=entries[i-4];
 if(!pluginKey(item.key)){say(item.why+"   /   Restore the original library and retry");return;}
 StringArray choices{"Retry "+pluginName(item.key),"Locate original VST3...","View load error..."};
 vector<String> keys;
 for(auto& p:song.plugins)if(p.id==item.key)for(auto& [key,xml]:catalog){
  auto d=parseDesc(xml);
  if(key!=p.id&&matches(p,d)&&installed(catalog,key)){
   choices.add("Reconnect   /   "+d.fileOrIdentifier);keys.push_back(key);
  }
 }
 int choice=menu(choices);
 if(choice==0)enablePlugins();
 if(choice==1)scans();
 if(choice==2)AlertWindow::showMessageBox(MessageBoxIconType::WarningIcon,pluginName(item.key),
   item.why+"\n\nSaved ID   "+item.key+"\nRescan the original file or import registrations from a trusted Vortex build. Your saved settings are retained.","Done",this);
 if(choice>=3)relink(item.key,keys.at(choice-3),item.instrument);
}
}
