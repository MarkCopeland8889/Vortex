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
   require(dir.getChildFile(id+".xml").replaceWithText(text),"Cannot save scan results");known[id]=text;++ok;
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
