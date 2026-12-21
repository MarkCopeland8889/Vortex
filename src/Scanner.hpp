#pragma once
#include "Engine.hpp"
namespace va {
inline String keyForClass(const PluginDescription& d){
 return "v3-"+MD5(((File::isAbsolutePath(d.fileOrIdentifier)&&File(d.fileOrIdentifier).isAChildOf(assets("Processors"))?"stock/"+File(d.fileOrIdentifier).getRelativePathFrom(assets("Processors")).replaceCharacter('\\','/'):d.fileOrIdentifier)+"|"+String(d.uniqueId)).toUTF8()).toHexString();
}
inline void stockCatalog(Catalog& catalog){
 auto root=assets("Processors");auto xml=parseXML(root.getChildFile("Stock.xml"));
 if(!xml||!xml->hasTagName("plugins"))return;
 for(auto* z:xml->getChildIterator()){
  PluginDescription d;if(!d.loadFromXml(*z)||d.pluginFormatName!="VST3")continue;
  auto rel=d.fileOrIdentifier;
  if(rel.contains("..")||rel.containsAnyOf(":\\")||rel.startsWith("/")||!rel.endsWithIgnoreCase(".vst3"))continue;
  auto path=root.getChildFile(rel);
  if(!path.exists()||path.isSymbolicLink()||!path.isAChildOf(root))continue;
  d.fileOrIdentifier=path.getFullPathName();
  catalog.emplace(keyForClass(d),d.createXml()->toString());
 }
}
// Validate each locally registered class, including its original module ID.
// Song files can never introduce executable paths.
inline int readRegistrations(Catalog& catalog,File directory){
 int count=0;
 if(!directory.isDirectory()||directory.isSymbolicLink())return 0;
 for(auto file:directory.findChildFiles(File::findFiles,false,"v3-*.xml")){
  auto id=file.getFileNameWithoutExtension().toLowerCase();
  if(!pluginKey(id)||file.isSymbolicLink()||file.getSize()>1048576)continue;
  try{
   auto xml=file.loadFileAsString();
   if(xml.containsIgnoreCase("<!DOCTYPE")||xml.containsIgnoreCase("<!ENTITY"))continue;
   auto d=parseDesc(xml);
   if(!File::isAbsolutePath(d.fileOrIdentifier)||!d.fileOrIdentifier.endsWithIgnoreCase(".vst3")||id!=keyForClass(d))continue;
   File f(d.fileOrIdentifier);
   if(f.isSymbolicLink()||f.isAChildOf(assets("Processors")))continue;
   catalog[id]=xml;++count;
  }catch(const std::exception&){}
 }
 return count;
}
inline void saveRegistration(File folder,String id,const String& xml){
 TemporaryFile tmp(folder.getChildFile(id+".xml"));
 auto file=tmp.getFile();
 require(file.replaceWithText(xml)&&file.getSize()<=1048576&&keyForClass(parseDesc(file.loadFileAsString()))==id&&tmp.overwriteTargetFileWithTemporary(),
         "Cannot save plug-in registration");
}
inline bool installed(const Catalog& catalog,const String& id){
 auto it=catalog.find(id);if(it==catalog.end())return false;
 auto path=parseDesc(it->second).fileOrIdentifier;
 return File::isAbsolutePath(path)&&File(path).exists()&&!File(path).isSymbolicLink();
}
inline void describePlugins(Song& song,const Catalog& catalog){
 std::set<String> wanted;
 auto chain=[&](auto& effects){for(auto& f:effects)if(pluginKey(f.name))wanted.insert(f.name);};
 chain(song.inserts);
 for(auto& t:song.tracks){if(t.sound==external)wanted.insert(t.instrument);chain(t.inserts);}
 vector<PluginIdentity> saved;
 for(auto& id:wanted){
  if(auto it=catalog.find(id);it!=catalog.end()){
   auto d=parseDesc(it->second);
   if(d.name.isNotEmpty())saved.push_back({id,d.name.substring(0,256),d.manufacturerName.substring(0,256),d.uniqueId,d.isInstrument});
  }else for(auto& p:song.plugins)if(p.id==id)saved.push_back(p);
 }
 song.plugins=std::move(saved);
}
inline void replaceClass(Song& song,String from,String to){
 auto chain=[&](vector<Fx>& list){for(auto& f:list)if(f.name==from)f.name=to;};
 chain(song.inserts);
 for(auto& t:song.tracks){
  if(t.instrument==from){
   t.instrument=to;
   for(auto& lane:t.lanes.lanes)if(lane.target.startsWith(from+"."))lane.target=to+lane.target.substring(from.length());
  }
  chain(t.inserts);
 }
}
inline bool matches(const PluginIdentity& p,const PluginDescription& d){
 return p.uid&&p.maker.isNotEmpty()&&d.uniqueId==p.uid&&d.isInstrument==p.instrument&&d.name==p.name&&d.manufacturerName==p.maker;
}
inline bool usedAs(const Song& s,const String& id,bool instrument){
 bool voice=false,effect=false;
 auto list=[&](auto& chain){for(auto& fx:chain)if(fx.name==id)effect=true;};
 list(s.inserts);
 for(auto& t:s.tracks){if(t.sound==external&&t.instrument==id)voice=true;list(t.inserts);}
 return voice!=effect&&voice==instrument;
}
// A moved class can reconnect only through an unambiguous trusted catalog
// match. Earlier projects continue to use their exact ID or an explicit rescan.
inline int reconnect(Song& s,const Catalog& catalog){
 int restored=0;
 for(auto& p:s.plugins){
  if(!p.uid||p.maker.isEmpty()||installed(catalog,p.id)||!usedAs(s,p.id,p.instrument))continue;
  if(auto old=catalog.find(p.id);old!=catalog.end()&&!matches(p,parseDesc(old->second)))continue;
  String candidate;
  for(auto& [key,xml]:catalog){
   auto d=parseDesc(xml);
   if(!matches(p,d)||!installed(catalog,key))continue;
   if(candidate.isNotEmpty()){candidate.clear();break;}
   candidate=key;
  }
  if(candidate.isNotEmpty()){replaceClass(s,p.id,candidate);++restored;}
 }
 if(restored)describePlugins(s,catalog);
 return restored;
}
struct ScanQueue {
 File dir;
 vector<File> files;
 std::set<String> failures;
 Catalog& known;
 unique_ptr<TemporaryFile> result;
 unique_ptr<ChildProcess> process;
 size_t index=0;
 int ok=0,failed=0;double started=0;
 bool stopped=false,finished=false;
 String status;
 static File failList(File root){return root.getChildFile("Retry.txt");}
 ScanQueue(Catalog& c,File directory,vector<File> paths):dir(directory),known(c){
  require(dir.createDirectory().wasOk(),"Cannot create plug-in index");
  StringArray old;auto retry=failList(dir);if(retry.existsAsFile())old.addLines(retry.loadFileAsString());
  for(auto& path:old)if(path.isNotEmpty())failures.insert(path);
  std::set<String> seen;for(auto& f:paths){
   if(!f.hasFileExtension("vst3")||f.isSymbolicLink())continue;
   if(seen.insert(f.getFullPathName().toLowerCase()).second)files.push_back(f);
  }
  require(!files.empty(),"No VST3 candidates selected");status="Waiting to scan";
 }
 ~ScanQueue(){stop();}
 void stop(){
  if(process&&process->isRunning()){process->kill();process->waitForProcessToFinish(500);}
  process.reset();result.reset();stopped=true;
 }
 void accept(File candidate){
  auto report=result->getFile();
  require(report.getSize()>0&&report.getSize()<=1048576,"Invalid scanner response");
  auto xml=parseXML(report);
  require(xml&&xml->hasTagName("plugins")&&xml->getNumChildElements()>0,"Empty scanner response");
  Catalog batch;
  for(auto* child:xml->getChildIterator()){
   auto text=child->toString();auto d=parseDesc(text);
   // JUCE may report the module inside a Windows VST3 bundle. Only
   // accept this exact child of the bundle the user explicitly selected.
   if(!d.fileOrIdentifier.equalsIgnoreCase(candidate.getFullPathName())){
    auto contents=candidate.getChildFile("Contents"),arch=contents.getChildFile("x86_64-win");
    auto binary=arch.getChildFile(candidate.getFileName());
    require(candidate.isDirectory()&&!candidate.isSymbolicLink()&&!contents.isSymbolicLink()&&!arch.isSymbolicLink()&&
     !binary.isSymbolicLink()&&binary.existsAsFile()&&d.fileOrIdentifier.equalsIgnoreCase(binary.getFullPathName()),"Unexpected plug-in path");
   }
   d.fileOrIdentifier=candidate.getFullPathName();
   batch[keyForClass(d)]=d.createXml()->toString();
  }
  for(auto& [id,text]:batch){
   saveRegistration(dir,id,text);known[id]=text;++ok;
  }
 }
 void poll(){
  if(finished||stopped)return;
  if(index==files.size()){finished=true;status=String(ok)+" VST3 classes registered   /   "+String(failed)+" failed";return;}
  auto file=files[index];
  String error;
  try{
   if(!process){
    result=make_unique<TemporaryFile>(dir.getChildFile("class-scan.xml"));process=make_unique<ChildProcess>();
    status="Scanning "+String((int)index+1)+" of "+String((int)files.size())+"   "+file.getFileName()+"   /   Click Scan to cancel";
    started=Time::getMillisecondCounterHiRes();
    require(file.exists()&&process->start(StringArray{executable().getFullPathName(),"--probe",file.getFullPathName(),result->getFile().getFullPathName()},0),"Could not launch scanner");
    return;
   }
   if(process->isRunning()){
    if(Time::getMillisecondCounterHiRes()-started<15000)return;
    process->kill();process->waitForProcessToFinish(500);throw std::runtime_error("Timed out");
   }
   require(process->getExitCode()==0,"Plug-in did not complete scan");
   accept(file);failures.erase(file.getFullPathName());
  }catch(const std::exception& e){
   error=e.what();failures.insert(file.getFullPathName());++failed;
   dir.getChildFile("Failures.log").appendText(Time::getCurrentTime().toISO8601(true)+"  "+file.getFullPathName()+"   "+error+"\n");
  }
  StringArray names;for(auto& path:failures)names.add(path);
  failList(dir).replaceWithText(names.joinIntoString("\n"));
  result.reset();process.reset();++index;
 }
};
}
