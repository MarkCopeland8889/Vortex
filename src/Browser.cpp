#include "Browser.h"
#include <windows.h>
#include <shlobj.h>
#include <wrl.h>
#include <WebView2.h>
#include <algorithm>
#include <cwctype>
#include <cmath>
namespace va {
using Microsoft::WRL::Callback;
using Microsoft::WRL::ComPtr;
bool Browser::allowed(const std::wstring& uri){
 auto eq=uri.find(L"://");
 if(eq!=4&&eq!=5)return false;
 auto scheme=uri.substr(0,eq);
 for(auto& c:scheme)c=static_cast<wchar_t>(std::towlower(c));
 if(scheme!=L"http"&&scheme!=L"https")return false;
 if(uri.size()>32768||uri.find_first_of(L"\\\n\r\t")!=std::wstring::npos)return false;
 auto host=uri.substr(eq+3,uri.find_first_of(L"/?#",eq+3)-(eq+3));
 return !host.empty()&&host.find_first_of(L" @")==std::wstring::npos;
}
namespace {
std::wstring take(LPWSTR value){
 std::wstring s=value?value:L"";CoTaskMemFree(value);return s;
}
}
std::wstring downloadsDirectory(){
 PWSTR path=nullptr;
 if(FAILED(SHGetKnownFolderPath(FOLDERID_Downloads,KF_FLAG_DONT_VERIFY,nullptr,&path)))return {};
 return take(path);
}
struct Browser::State : std::enable_shared_from_this<State>{
 HWND parent{};
 Info status;
 RECT bounds{};
 bool showing=false,disposed=false;
 double factor=1;
 std::wstring pending;
 ComPtr<ICoreWebView2Controller> controller;
 ComPtr<ICoreWebView2> view;
 void problem(const wchar_t* text){status.busy=false;status.problem=text;}
 void layout(){
  if(!controller||disposed)return;
  controller->put_Bounds(bounds);
  controller->put_IsVisible(showing);
  controller->put_ZoomFactor(factor);
  controller->NotifyParentWindowPositionChanged();
  ComPtr<ICoreWebView2_8> audio;
  if(view&&SUCCEEDED(view.As(&audio)))audio->put_IsMuted(!showing);
 }
 void navigate(const std::wstring& target){
  if(!Browser::allowed(target)){problem(L"Enter an HTTP or HTTPS address.");return;}
  if(!view){pending=target;return;}
  status.busy=true;status.problem.clear();
  if(FAILED(view->Navigate(target.c_str())))problem(L"Could not open this address.");
 }
 void update(){
  if(!view||disposed)return;
  LPWSTR url=nullptr,title=nullptr;BOOL can=FALSE;
  view->get_Source(&url);view->get_DocumentTitle(&title);
  auto address=take(url);status.title=take(title);
  if(Browser::allowed(address))status.uri=address;
  view->get_CanGoBack(&can);status.back=can!=FALSE;
  view->get_CanGoForward(&can);status.forward=can!=FALSE;
 }
 void connect(ICoreWebView2Controller* created){
  controller=created;
  if(FAILED(controller->get_CoreWebView2(&view))||!view){problem(L"Browser initialization failed.");return;}
  ComPtr<ICoreWebView2Settings> settings;
  if(SUCCEEDED(view->get_Settings(&settings))){
   settings->put_IsWebMessageEnabled(FALSE);settings->put_AreHostObjectsAllowed(FALSE);
   settings->put_AreDevToolsEnabled(FALSE);settings->put_IsStatusBarEnabled(TRUE);
   ComPtr<ICoreWebView2Settings3> keys;
   if(SUCCEEDED(settings.As(&keys)))keys->put_AreBrowserAcceleratorKeysEnabled(TRUE);
   ComPtr<ICoreWebView2Settings4> privacy;
   if(SUCCEEDED(settings.As(&privacy))){privacy->put_IsPasswordAutosaveEnabled(FALSE);privacy->put_IsGeneralAutofillEnabled(FALSE);}
  }
  auto weak=weak_from_this();
  EventRegistrationToken cookie{};
  HRESULT guard=view->add_NavigationStarting(Callback<ICoreWebView2NavigationStartingEventHandler>(
   [weak](ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs* e)->HRESULT{
    auto self=weak.lock();LPWSTR address=nullptr;e->get_Uri(&address);auto url=take(address);
    if(!self||!Browser::allowed(url)){
     e->put_Cancel(TRUE);if(self)self->problem(L"Only HTTP and HTTPS pages open in Vortex.");
    }else{self->status.busy=true;self->status.problem.clear();}
    return S_OK;
   }).Get(),&cookie);
  if(FAILED(guard)){problem(L"Could not configure navigation.");return;}
  view->add_NavigationCompleted(Callback<ICoreWebView2NavigationCompletedEventHandler>(
   [weak](ICoreWebView2*,ICoreWebView2NavigationCompletedEventArgs* e)->HRESULT{
    if(auto self=weak.lock()){
     BOOL ok=FALSE;e->get_IsSuccess(&ok);self->status.busy=false;++self->status.finished;
     COREWEBVIEW2_WEB_ERROR_STATUS err{};e->get_WebErrorStatus(&err);
     if(!ok&&err!=COREWEBVIEW2_WEB_ERROR_STATUS_OPERATION_CANCELED)self->problem(L"Page unavailable. Retry or open externally.");
     self->update();
    }return S_OK;
   }).Get(),&cookie);
  view->add_HistoryChanged(Callback<ICoreWebView2HistoryChangedEventHandler>(
   [weak](ICoreWebView2*,IUnknown*)->HRESULT{if(auto self=weak.lock())self->update();return S_OK;}).Get(),&cookie);
  view->add_DocumentTitleChanged(Callback<ICoreWebView2DocumentTitleChangedEventHandler>(
   [weak](ICoreWebView2*,IUnknown*)->HRESULT{if(auto self=weak.lock())self->update();return S_OK;}).Get(),&cookie);
  view->add_SourceChanged(Callback<ICoreWebView2SourceChangedEventHandler>(
   [weak](ICoreWebView2*,ICoreWebView2SourceChangedEventArgs*)->HRESULT{if(auto self=weak.lock())self->update();return S_OK;}).Get(),&cookie);
  view->add_PermissionRequested(Callback<ICoreWebView2PermissionRequestedEventHandler>(
   [](ICoreWebView2*,ICoreWebView2PermissionRequestedEventArgs* e)->HRESULT{
    e->put_State(COREWEBVIEW2_PERMISSION_STATE_DENY);return S_OK;
   }).Get(),&cookie);
  view->add_NewWindowRequested(Callback<ICoreWebView2NewWindowRequestedEventHandler>(
   [weak](ICoreWebView2*,ICoreWebView2NewWindowRequestedEventArgs* e)->HRESULT{
    e->put_Handled(TRUE);BOOL user=FALSE;e->get_IsUserInitiated(&user);
    if(auto self=weak.lock();self&&user){
     LPWSTR p=nullptr;e->get_Uri(&p);auto address=take(p);
     if(Browser::allowed(address))self->navigate(address);
    }return S_OK;
   }).Get(),&cookie);
  ComPtr<ICoreWebView2_18> links;
  if(SUCCEEDED(view.As(&links)))links->add_LaunchingExternalUriScheme(Callback<ICoreWebView2LaunchingExternalUriSchemeEventHandler>(
   [](ICoreWebView2*,ICoreWebView2LaunchingExternalUriSchemeEventArgs* e)->HRESULT{e->put_Cancel(TRUE);return S_OK;}).Get(),&cookie);
  view->add_ProcessFailed(Callback<ICoreWebView2ProcessFailedEventHandler>(
   [weak](ICoreWebView2*,ICoreWebView2ProcessFailedEventArgs* e)->HRESULT{
    COREWEBVIEW2_PROCESS_FAILED_KIND kind{};e->get_ProcessFailedKind(&kind);
    if(kind==COREWEBVIEW2_PROCESS_FAILED_KIND_BROWSER_PROCESS_EXITED||kind==COREWEBVIEW2_PROCESS_FAILED_KIND_RENDER_PROCESS_EXITED){
     if(auto self=weak.lock()){self->status.ready=false;self->problem(L"Browser stopped. Reload to restart.");}
    }
    return S_OK;
   }).Get(),&cookie);
  status.ready=true;status.busy=false;layout();
  if(!pending.empty())navigate(pending);
 }
 void open(const std::wstring& dir){
  auto weak=weak_from_this();status.busy=true;
  HRESULT hr=CreateCoreWebView2EnvironmentWithOptions(nullptr,dir.c_str(),nullptr,
   Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
    [weak](HRESULT result,ICoreWebView2Environment* env)->HRESULT{
     auto self=weak.lock();if(!self||self->disposed||!IsWindow(self->parent))return S_OK;
     if(FAILED(result)||!env){self->problem(L"WebView2 could not start. Check the runtime and profile folder.");return S_OK;}
     HRESULT create=env->CreateCoreWebView2Controller(self->parent,
      Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
       [weak](HRESULT result,ICoreWebView2Controller* control)->HRESULT{
        auto self=weak.lock();
        if(!self||self->disposed){if(control)control->Close();return S_OK;}
        if(FAILED(result)||!control)self->problem(L"Could not attach the embedded browser.");
        else self->connect(control);
        return S_OK;
       }).Get());
     if(FAILED(create))self->problem(L"Could not create a WebView2 window.");
     return S_OK;
    }).Get());
  if(FAILED(hr))problem(L"Install Microsoft Edge WebView2 Runtime and reopen Browser.");
 }
 void shutdown(){
  disposed=true;
  if(controller){controller->put_IsVisible(FALSE);controller->Close();}
  view.Reset();controller.Reset();
 }
};
Browser::~Browser(){close();}
void Browser::close(){if(state){state->shutdown();state.reset();}}
void Browser::start(void* parent,const std::wstring& profile,const std::wstring& url){
 close();state=std::make_shared<State>();state->parent=static_cast<HWND>(parent);
 if(allowed(url))state->pending=url;
 state->open(profile);
}
void Browser::place(int x,int y,int w,int h,bool visible){
 if(!state)return;
 double scale=GetDpiForWindow(state->parent)/96.;
 auto px=[&](int n){return LONG(std::lround(n*scale));};
 RECT b{px(x),px(y),px(x+w),px(y+h)};
 if(EqualRect(&b,&state->bounds)&&visible==state->showing)return;
 state->bounds=b;state->showing=visible;state->layout();
}
void Browser::navigate(const std::wstring& url){if(state)state->navigate(url);}
void Browser::goBack(){if(state&&state->view&&state->status.back)state->view->GoBack();}
void Browser::goForward(){if(state&&state->view&&state->status.forward)state->view->GoForward();}
void Browser::refresh(){
 if(state&&state->view){
  if(state->status.busy){state->view->Stop();state->status.busy=false;}
  else state->view->Reload();
 }
}
void Browser::zoom(double factor){if(state){state->factor=std::clamp(factor,.4,2.0);state->layout();}}
Browser::Info Browser::info()const{return state?state->status:Info{};}
}
