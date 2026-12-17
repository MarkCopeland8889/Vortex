#pragma once
#include "../src/Studio.hpp"
#include "../src/Browser.h"
namespace va {
inline int checkBrowser(File folder,bool online){
 folder.createDirectory();auto log=folder.getChildFile(online?"splice.txt":"browser.txt");log.replaceWithText("Vortex embedded WebView2, hidden desktop peer\n");
 try{
  int checks=0;
  auto pass=[&](bool value,String detail){require(value,detail);++checks;log.appendText("PASS "+detail+"\n");};
  pass(!Browser::allowed(L"file:///C:/")&&!Browser::allowed(L"javascript:alert(1)")&&!Browser::allowed(L"https://x@site.test")&&Browser::allowed(L"https://splice.com/"),"Top-level address policy");
  Component parent;parent.setSize(1024,700);parent.addToDesktop(ComponentPeer::windowIsTemporary);
  auto profile=folder.getChildFile("Test profile");profile.createDirectory();
  auto engine=make_unique<Transport>();auto song=example();engine->publish(make_unique<Renderer>(song,48000));engine->send({Action::play});
  LibraryPane pane(*engine,profile);
  parent.addAndMakeVisible(pane);pane.setBounds(50,30,920,650);
  auto& web=pane.web;
  auto wait=[&](auto ready,int ms){
   double until=Time::getMillisecondCounterHiRes()+ms;
   while(!ready()&&Time::getMillisecondCounterHiRes()<until){
    MessageManager::getInstance()->runDispatchLoopUntil(15);pane.tick();
    engine->process(nullptr,0,nullptr,0,block);
   }
   if(!ready()){auto s=web.info();log.appendText("State  "+String(s.uri.c_str())+"  "+String(s.title.c_str())+"  "+String(s.problem.c_str())+"\n");}
   return ready();
  };
  StreamingSocket server;std::jthread serving;
  String home="https://splice.com/";
  if(!online){
   require(server.createListener(0,"127.0.0.1"),"Loopback server failed");
   home="http://127.0.0.1:"+String(server.getBoundPort())+"/one";
   serving=std::jthread([&](std::stop_token stop){
    while(!stop.stop_requested()){
     if(server.waitUntilReady(true,50)<=0)continue;
     unique_ptr<StreamingSocket> connection(server.waitForNextConnection());
     if(!connection||connection->waitUntilReady(true,500)<=0)continue;
     char request[4096]{};int n=connection->read(request,4095,false);if(n<=0)continue;
     auto title=String::fromUTF8(request,n).contains("GET /two")?"Second":"First";
     String body=String("<!doctype html><title>")+title+"</title><p>Vortex browser test</p>";
     String reply="HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: "+String(body.length())+"\r\nConnection: close\r\n\r\n"+body;
     connection->write(reply.toRawUTF8(),int(reply.getNumBytesAsUTF8()));
    }
   });
  }
  pane.homeUrl=home;pane.change(LibraryPane::browser);
  web.place(50,100,920,520,true);
  pass(wait([&]{return web.info().ready;},16000),"Created a Chromium controller in the hidden Vortex window");
  pass(wait([&]{auto s=web.info();return s.finished&&s.problem.empty()&&!s.busy&&!s.title.empty()&&!s.uri.empty();},online?30000:12000),"Page loaded with a title");
  log.appendText("Page  "+String(web.info().title.c_str()).substring(0,120)+"\n");
  pass(pane.address.getText()==String(web.info().uri.c_str()),"Library address reflects the page URL");
  pass(engine->running&&engine->beat>0,"Playback advances while the page loads");
  if(online){
   pass(String(web.info().title.c_str()).containsIgnoreCase("Splice"),"Public Splice page in embedded engine");
  }else{
   pass(web.info().title==L"First","First page");
   pane.toggleBookmark();pass(LibraryPrefs(profile).bookmarked(home),"Star adds current page");
   pane.toggleBookmark();pass(!LibraryPrefs(profile).bookmarked(home),"Star removes current page");
   pane.change(LibraryPane::ai);pane.setBounds(200,80,430,450);
   pane.change(LibraryPane::browser);web.place(206,231,424,299,true);
   pane.visit(home.dropLastCharacters(3)+"two");
   pass(wait([&]{auto i=web.info();return i.title==L"Second"&&i.back&&!i.busy;},6000),"Navigate to second page after hide, show and resize");
   web.goBack();pass(wait([&]{auto i=web.info();return i.title==L"First"&&i.forward&&!i.busy;},5000),"Back");
   web.goForward();pass(wait([&]{auto i=web.info();return i.title==L"Second"&&!i.busy;},5000),"Forward");
   auto count=web.info().finished;web.refresh();
   pass(wait([&]{auto i=web.info();return i.finished>count&&i.title==L"Second";},5000),"Reload");
  }
  web.close();pass(!web.info().ready,"Closed before parent teardown");
  log.appendText(String(checks)+" browser checks passed\n");return 0;
 }catch(const std::exception& e){log.appendText("FAIL "+String(e.what())+"\n");return 1;}
}
}
