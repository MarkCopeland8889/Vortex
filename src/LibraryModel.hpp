#pragma once
#include "Ink.hpp"
#include "Browser.h"
namespace va {
inline bool isSample(const File& f){return f.hasFileExtension("wav;wave;flac;aif;aiff;mp3;ogg;oga;bwf");}
inline bool isMidi(const File& f){return f.hasFileExtension("mid;midi");}
inline bool isBank(const File& f){return f.hasFileExtension("sf2;sfz");}
inline String siteFor(String input){
 auto text=input.trim();
 if(text.isEmpty()||text.length()>8192)return {};
 if(text.contains("://"))return Browser::allowed(text.toWideCharPointer())?text:String{};
 if(text.containsAnyOf("\\\r\n")||text.startsWith("/")||text.startsWithIgnoreCase("javascript:")||
    text.startsWithIgnoreCase("data:")||text.startsWithIgnoreCase("file:"))return {};
 auto host=text.upToFirstOccurrenceOf("/",false,false);
 if(!host.containsChar(' ')&&(host.containsChar('.')||host=="localhost"||host.startsWith("localhost:")||host.startsWith("["))){
  auto url="https://"+text;return Browser::allowed(url.toWideCharPointer())?url:String{};
 }
 return "https://www.google.com/search?q="+URL::addEscapeChars(text,true);
}
struct LibraryPrefs {
 struct Bookmark {String name,url;};
 File root;
 vector<File> pins;
 vector<Bookmark> marks;
 float volume=.63f;
 explicit LibraryPrefs(File path):root(path){
  marks={{"Splice","https://splice.com/"},{"Freesound","https://freesound.org/"},{"BandLab","https://www.bandlab.com/"}};
  auto file=location();if(file==File{}||!file.existsAsFile()||file.getSize()>524288)return;
  auto xml=parseXML(file);
  if(!xml||!xml->hasTagName("vortex-library"))return;
  marks.clear();volume=std::clamp(float(xml->getDoubleAttribute("volume",.63)),0.f,1.f);
  for(auto* item:xml->getChildIterator()){
   auto v=item->getStringAttribute("value");
   if(item->hasTagName("pin")&&pins.size()<64&&File::isAbsolutePath(v))pins.emplace_back(v);
   if(item->hasTagName("bookmark")&&marks.size()<128&&Browser::allowed(v.toWideCharPointer()))
    marks.push_back({item->getStringAttribute("label",v).substring(0,80),v});
  }
 }
 File location()const{return root==File{}?File{}:root.getChildFile("Library.xml");}
 void save(){
  if(root==File{})return;
  require(root.createDirectory().wasOk(),"Cannot create library settings folder");
  XmlElement xml("vortex-library");xml.setAttribute("volume",double(volume));
  for(auto f:pins)xml.createNewChildElement("pin")->setAttribute("value",f.getFullPathName());
  for(auto& b:marks){
   auto* item=xml.createNewChildElement("bookmark");item->setAttribute("label",b.name);item->setAttribute("value",b.url);
  }
  TemporaryFile file(location());require(xml.writeTo(file.getFile())&&file.overwriteTargetFileWithTemporary(),"Could not save library preferences");
 }
 bool pinned(const File& path)const{return std::find(pins.begin(),pins.end(),path)!=pins.end();}
 void togglePin(File path){
  if(pinned(path))std::erase(pins,path);
  else{require(path.isDirectory()&&pins.size()<64,"Choose an accessible folder or unpin another one");pins.insert(pins.begin(),path);}
  save();
 }
 bool bookmarked(String url)const{for(auto& b:marks)if(b.url==url)return true;return false;}
 void toggleMark(String label,String url){
  require(Browser::allowed(url.toWideCharPointer())&&url.length()<8192,"Choose a website to bookmark");
  if(bookmarked(url))std::erase_if(marks,[&](auto& b){return b.url==url;});
  else{
   require(marks.size()<128,"Remove a bookmark first");
   if(label.trim().isEmpty())label=URL(url).getDomain();
   marks.insert(marks.begin(),{label.substring(0,80),url});
  }
  save();
 }
};
struct LibraryItem {
 String name,detail;
 File file;
 bool folder=false;
 int patch=-1;
 bool audio()const{return patch>=0||isSample(file)||isMidi(file)||isBank(file);}
};
struct Place {
 enum Kind {sounds,computer,directory} kind=sounds;
 File path;
 bool operator==(const Place&)const=default;
 String title()const{return kind==sounds?"Sound library":kind==computer?"This PC":path.getFullPathName();}
};
// A single worker lists only the requested level. Stale jobs cannot replace
// a later selection. Network drives never run inside paint or audio callbacks.
class DirectorySource {
 struct Result {uint64_t ticket=0;vector<LibraryItem> entries;String error;};
 struct Request {uint64_t ticket=0;Place place;};
 std::atomic<uint64_t> serial{0};
 std::mutex guard;
 std::condition_variable_any wake;
 Request pending;
 std::optional<Result> ready;
 std::jthread worker;
 void run(std::stop_token token){
  for(;;){
   Request request;
   {
    std::unique_lock g(guard);
    if(!wake.wait(g,token,[&]{return pending.ticket!=0;}))return;
    request=pending;pending={};
   }
   Result result;result.ticket=request.ticket;
   auto list=[&](File file,bool folder){
    auto name=file.getFileName();if(name.isEmpty())name=file.getFullPathName();
    result.entries.push_back({name,folder?String("Folder"):file.getFileExtension().substring(1).toUpperCase(),file,folder});
   };
   try{
    if(request.place.kind==Place::computer){
     Array<File> drives;File::findFileSystemRoots(drives);for(auto& f:drives)list(f,true);
    }else{
     auto path=request.place.path;
     require(path.isDirectory(),"Folder unavailable. Check the path or drive.");
     for(auto& entry:RangedDirectoryIterator(path,false,"*",File::findFilesAndDirectories)){
      if(token.stop_requested())return;
      if(request.ticket!=serial.load())break;
      list(entry.getFile(),entry.isDirectory());
     }
     std::sort(result.entries.begin(),result.entries.end(),[](auto& a,auto& b){
      if(a.folder!=b.folder)return a.folder;
      return a.name.compareNatural(b.name)<0;
     });
    }
   }catch(const std::exception& e){result.error=String::fromUTF8(e.what());}
   std::lock_guard g(guard);if(result.ticket==serial.load())ready=std::move(result);
  }
 }
public:
 void cancel(){++serial;std::lock_guard g(guard);pending={};ready.reset();}
 void request(Place place){
  cancel();std::lock_guard g(guard);
  if(!worker.joinable())worker=std::jthread([this](std::stop_token t){run(t);});
  pending={serial.load(),place};wake.notify_one();
 }
 bool poll(vector<LibraryItem>& into,String& error){
  std::lock_guard g(guard);if(!ready)return false;
  into=std::move(ready->entries);error=ready->error;ready.reset();return true;
 }
};
inline vector<SoundChoice> presetIndex(){
 // The packaged CSV avoids opening two large SoundFonts just to show names.
 auto file=executable().getSiblingFile("Sound catalog.csv");
 if(!file.existsAsFile())file=executable().getSiblingFile("verification").getChildFile("Sound catalog.csv");
 if(!file.existsAsFile()||file.getSize()>8000000)return soundChoices();
 StringArray lines;file.readLines(lines);vector<SoundChoice> result;
 for(int i=1;i<lines.size();++i){
  auto fields=StringArray::fromTokens(lines[i],",","\"");
  if(fields.size()!=4)continue;
  for(auto& s:fields)s=s.unquoted().replace("\"\"","\"");
  if(fields[0].isNotEmpty()&&fields[2].isNotEmpty())result.push_back({fields[0],fields[1],fields[2],fields[3].getIntValue()});
 }
 return result.empty()?soundChoices():result;
}
}
