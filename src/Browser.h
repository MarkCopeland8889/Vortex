#pragma once
#include <string>
#include <memory>
namespace va {
std::wstring downloadsDirectory();
// Only navigation state crosses this boundary. Web pages have no DAW bridge.
struct Browser {
 struct State;
 std::shared_ptr<State> state;
 struct Info {
  std::wstring uri,title,problem;
  bool ready=false,busy=false,back=false,forward=false;
  unsigned finished=0;
 };
 Browser()=default;
 Browser(const Browser&)=delete;
 Browser& operator=(const Browser&)=delete;
 ~Browser();
 static bool allowed(const std::wstring&);
 void start(void* parent,const std::wstring& profile,const std::wstring& uri);
 void close();
 void place(int x,int y,int w,int h,bool visible);
 void navigate(const std::wstring&);
 void goBack();
 void goForward();
 void refresh();
 void zoom(double);
 Info info()const;
};
}
