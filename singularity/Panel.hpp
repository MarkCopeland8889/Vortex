#pragma once
#include "Live.hpp"
#include "TableTools.hpp"
#include "Performance.hpp"
#include "Design.hpp"
#include <juce_gui_basics/juce_gui_basics.h>
#include <deque>
#include <functional>
namespace sg {
using Str=j::String;using Rect=j::Rectangle<float>;using Color=j::Colour;using G=j::Graphics;
using Fn=std::function<void()>;using Words=j::StringArray;
const Color bg(0xff101117),card(0xff1b1c25),tile(0xff252734),edge(0xff363845),ink(0xfff2f2fa),
    grey(0xffa7a9ba),violet(0xffb8a0ff),mint(0xff7be2ca),gold(0xfff1c278),rose(0xfffa96aa);
const Color shades[]={mint,violet,gold,rose};
const Words modes{"Wavetable","Analog","Sample","Multisample","Granular","Spectral","Additive","FM / PM"};
const Words roleNames{"All notes","Root","Third","Fifth","Seventh","Extension","Custom","Bottom","Top"};
inline Str pitchLabel(int n){return j::MidiMessage::getMidiNoteName(n,true,true,4);}
inline Str letter(int n){return Str::charToString(char('A'+n));}
struct Skin:j::LookAndFeel_V4{
    Skin(){
        setColour(j::PopupMenu::backgroundColourId,card);setColour(j::PopupMenu::textColourId,ink);
        setColour(j::PopupMenu::highlightedBackgroundColourId,violet);setColour(j::PopupMenu::highlightedTextColourId,bg);
        setColour(j::TextEditor::backgroundColourId,tile);setColour(j::TextEditor::textColourId,ink);
        setColour(j::TextEditor::focusedOutlineColourId,mint);setColour(j::TextEditor::highlightColourId,violet.withAlpha(.4f));
    }
};
struct Panel final:j::Component,j::Timer,j::FileDragAndDropTarget{
    bool localTab=false,building=false,candidateActive=false;
    Str recipe="warm wide pad",recipeError;
    std::unique_ptr<Proposal> proposal;
    j::Array<j::File> personal;
    std::function<void(const Sound&)> monitorPatch;
    std::function<void(int,float)> hostNote;
    std::function<void(bool)> hostSustain;
    std::function<void()> readHost;
    std::function<void()> applyPatch,hostPlay,hostReset,hostPanic;
    Skin skin;Session state;Sound compare;std::vector<Sound> sounds=factory();
    std::deque<Session> history,future;bool alternate=false,connected=false;
    Live live;j::AudioDeviceManager device;std::unique_ptr<j::MidiInput> input;
    j::File home;std::unique_ptr<j::FileChooser> chooser;std::unique_ptr<j::TextEditor> typing;
    std::function<void(Str)> enter;
    struct Area{Rect r;Str title;Fn click;std::function<void(float,float)> move;Fn precise;bool key=false;};
    std::vector<Area> areas;Area held{};int pressed=-1;
    int page=0,slot=0,frame=0,env=0,filter=0,bank=0,lfo=0,curve=0,macroBank=0,tab=0,selected=-1,presetPage=0;
    bool morphPage=false,patternPage=false;
    bool phases=false,showAll=false,shift=false;
    Str message="Hold Z and X together to compare the two G4 voices.",query,port="MIDI input";
    float scale=1,peak=0,xOffset=0,yOffset=0;double msgAt=0;
    array<bool,256> suppressed{};array<int,256> playing{};array<int,4> passes{};int serial=5000000,octave=4;
    int mouseNote=0;int dragged=-1;Str hover;
    static constexpr int W=1180,H=790;
    static constexpr const char* keyboard="AWSEDFTGYHUJKOLP";
    Panel(j::File folder,bool audible):home(folder){
        setLookAndFeel(&skin);setOpaque(true);setWantsKeyboardFocus(true);setSize(W,H);
        state.sound=sounds.front();compare=state.sound;state.song=example();publish();
        if(audible){
            auto err=device.initialiseWithDefaultDevices(0,2);
            if(err.isEmpty()){device.addAudioCallback(&live);connected=true;}
            else say("No audio output. "+err);
            startTimerHz(24);
        }
    }
    ~Panel()override{
        stopTimer();if(input)input->stop();if(connected)device.removeAudioCallback(&live);
        device.closeAudioDevice();setLookAndFeel(nullptr);
    }
    Patch& p(){return state.sound.patch;}
    void say(Str s){message=s;msgAt=j::Time::getMillisecondCounterHiRes();repaint();}
    array<float,16> lastMacro{};
    void publish(){
        if(monitorPatch){monitorPatch(state.sound);repaint();return;}
        live.box.publish(state);
        for(int i=0;i<16;++i)if(lastMacro[i]!=p().macro[i]){
            lastMacro[i]=p().macro[i];live.send({Command::MacroMove,i,lastMacro[i]});
        }
        repaint();
    }
    void remember(){if(history.size()>=30)history.pop_front();history.push_back(state);future.clear();}
    void changeTime(bool redo){
        auto& from=redo?future:history;auto& to=redo?history:future;if(from.empty())return;
        stop();to.push_back(state);state=std::move(from.back());from.pop_back();selected=-1;publish();
    }
    void chooseSound(int i){
        stop();remember();int offset=p().transpose,tempo=p().bpm;state.sound=sounds[size_t(i)];
        p().transpose=offset;p().bpm=tempo;slot=env=0;publish();say(state.sound.description);
    }
    void stop(){
        if(hostNote){releaseKeys();return;}
        for(int i=0;i<256;++i)if(playing[i])suppressed[i]=true;
        live.send({Command::Stop});playing.fill(0);shift=false;mouseNote=0;
    }
    void listen(int i=-1){stop();live.send({Command::Play,i});}
    void timerCallback()override{
        if(monitorPatch){if(readHost)readHost();if(!typing&&hasKeyboardFocus(false))poll();repaint();return;}
        if(live.ready.load(std::memory_order_acquire)){
            if(live.capture.count>0){remember();state.song=live.capture;state.song.sort();selected=-1;publish();say("Captured "+Str(state.song.count)+" notes. Open Sequencer to edit.");}
            live.ready.store(false,std::memory_order_release);
        }
        if(live.overflow.exchange(false))say("Event or take limit reached. Check this recording before saving.");
        peak=std::max(peak*.86f,live.level.load());
        if(!typing && hasKeyboardFocus(false))poll();
        repaint();
    }
    bool mayStrike(int code,bool down){
        if(!down)suppressed[code]=false;
        return down && !suppressed[code] && !playing[code];
    }
    void poll(){
        if(hostSustain){shift=j::ModifierKeys::getCurrentModifiersRealtime().isShiftDown();hostSustain(shift);}
        if(hostNote&&j::ModifierKeys::getCurrentModifiersRealtime().isCtrlDown()){releaseKeys();return;}
        if(hostNote){for(int i=0;keyboard[i];++i){int c=keyboard[i];bool down=j::KeyPress::isKeyCurrentlyDown(c);if(!playing[c]&&down){playing[c]=12*(octave+1)+i;hostNote(playing[c],.78f);}else if(!down&&playing[c])hostNote(std::exchange(playing[c],0),0);}return;}
        auto down=[](int key){return j::KeyPress::isKeyCurrentlyDown(key);};
        auto mods=j::ModifierKeys::getCurrentModifiersRealtime();
        if(shift!=mods.isShiftDown()){shift=!shift;live.send({Command::Pedal,0,shift?1.f:0.f});}
        bool allow=!mods.isCtrlDown()&&!mods.isAltDown();
        for(int k=0;keyboard[k];++k){
            int code=keyboard[k];if(mayStrike(code,down(code))&&allow)playing[code]=trigger(12*(octave+1)+k);
            if(!down(code)&&playing[code])live.send({Command::Up,std::exchange(playing[code],0)});
        }
        for(int j=0;j<4;++j){
            int code="ZXCV"[j];
            if(mayStrike(code,down(code))&&allow)playing[code]=harmony(j);
            if(!down(code)&&playing[code])releaseChord(std::exchange(playing[code],0));
        }
    }
    int harmony(int which){
        int start=serial;serial+=3;
        for(int i=0;i<3;++i)live.send({Command::Down,0,0,chord(which,i,start,start,passes[which])});
        passes[which]=(passes[which]+1)%16;return start;
    }
    void releaseChord(int id){for(int i=0;i<3;++i)live.send({Command::Up,id+i});}
    int trigger(int n){
        Hit h;h.key=h.trigger=h.root=n;h.id=h.gesture=serial++;live.send({Command::Down,0,0,h});return h.id;
    }
    void releaseKeys(){
        if(hostSustain){shift=false;hostSustain(false);}
        if(hostNote){for(int& n:playing)if(n)hostNote(std::exchange(n,0),0);if(mouseNote)hostNote(std::exchange(mouseNote,0),0);return;}
        for(int i=0;i<256;++i)if(int id=std::exchange(playing[i],0)){
            if(i=='Z'||i=='X'||i=='C'||i=='V')releaseChord(id);else live.send({Command::Up,id});
        }
        if(shift)live.send({Command::Pedal});shift=false;
        if(mouseNote){if(mouseNote<0)releaseChord(-mouseNote);else live.send({Command::Up,mouseNote});mouseNote=0;}
    }
    void focusLost(FocusChangeType)override{releaseKeys();}
    bool keyPressed(const j::KeyPress& key)override{
        if(typing)return false;
        if(building && key.getKeyCode()==j::KeyPress::escapeKey){endRecipe(false);return true;}
        if(building && key.getModifiers().isCtrlDown())return true;
        if(monitorPatch&&key.getKeyCode()==j::KeyPress::spaceKey){hostPlay();return true;}
        if(key.getKeyCode()==j::KeyPress::spaceKey){if(live.running||live.rec)stop();else listen();return true;}
        if(key.getKeyCode()==j::KeyPress::escapeKey){stop();return true;}
        if(key.getModifiers().isCtrlDown()){
            if(key.getKeyCode()=='Z')changeTime(key.getModifiers().isShiftDown());
            if(key.getKeyCode()=='S')save(false);if(key.getKeyCode()=='O')load();
            return true;
        }
        poll();return true;
    }
    bool keyStateChanged(bool)override{if(!typing)poll();return true;}
    void box(G& g,Rect r,Color c,float rad=6){g.setColour(c);g.fillRoundedRectangle(r,rad);}
    void line(G& g,float x,float y,float x2,float y2,Color c,float width=1){g.setColour(c);g.drawLine(x,y,x2,y2,width);}
    void label(G& g,Rect r,Str s,float size=15,Color c=ink,int align=1,bool bold=false){
        g.setColour(c);g.setFont(j::Font(j::FontOptions("Segoe UI",size*1.095f,bold?j::Font::bold:j::Font::plain)));
        g.drawText(s,r,align==1?j::Justification::centredLeft:align==2?j::Justification::centredRight:j::Justification::centred,true);
    }
    void hit(Rect r,Str name,Fn fn,bool key=false){areas.push_back({r,name,std::move(fn),{},{},key});}
    void button(G& g,Rect r,Str title,Fn fn,bool on=false,Color c=violet,bool key=false){
        bool hoverNow=r.contains(pointer());
        box(g,r,on?c:hoverNow?edge:tile);label(g,r.reduced(5,0),title,14.5f,on?bg:ink,0,true);
        hit(r,title,std::move(fn),key);
    }
    void menu(Words names,int value,std::function<void(int)> action){
        j::PopupMenu pm;pm.setLookAndFeel(&skin);
        for(int i=0;i<names.size();++i)pm.addItem(i+1,names[i],true,value==i);
        pm.showMenuAsync(j::PopupMenu::Options{}.withTargetComponent(this).withMousePosition().withStandardItemHeight(27),
            [safe=j::Component::SafePointer<Panel>(this),action](int i){if(safe && i)action(i-1);});
    }
    void pick(G& g,Rect r,Str title,int& value,Words names,Color accent=mint){
        box(g,r,tile);label(g,r.reduced(9,0).withTrimmedRight(12),title+names[value],14,ink,1,true);
        auto x=r.getRight()-14,y=r.getCentreY();line(g,x-4,y-2,x,y+2,accent,1.6f);line(g,x,y+2,x+4,y-2,accent,1.6f);
        hit(r,title+names[value],[this,names,&value]{menu(names,value,[this,&value](int i){remember();value=i;publish();});});
    }
    void prompt(Rect r,Str initial,std::function<void(Str)> result){
        releaseKeys();enter=std::move(result);typing=std::make_unique<j::TextEditor>();
        auto& e=*typing;addAndMakeVisible(e);
        e.setBounds(int(r.getX()*scale+xOffset),int(r.getY()*scale+yOffset),int(std::max(105.f,r.getWidth())*scale),int(34*scale));
        e.setText(initial);e.setFont(j::Font(j::FontOptions(16*scale)));e.selectAll();e.grabKeyboardFocus();
        e.onReturnKey=[this]{finishText(true);};e.onEscapeKey=[this]{finishText(false);};
        e.onFocusLost=[this]{finishText(false);};
    }
    void finishText(bool accept){
        if(!typing)return;
        auto handle=j::Component::SafePointer<Panel>(this);auto* before=typing.get();
        j::MessageManager::callAsync([handle,accept,before]{
            if(!handle||handle->typing.get()!=before)return;
            auto text=before->getText();auto result=handle->enter;handle->typing.reset();
            if(accept)result(text);handle->grabKeyboardFocus();
        });
    }
    template<class T>void control(G& g,Rect r,Str title,T& value,float lo=0,float hi=1,Color accent=mint,bool log=false){
        float t=hi<=lo?0:log?std::log(float(value)/lo)/std::log(hi/lo):(float(value)-lo)/(hi-lo);
        box(g,r,tile,5);label(g,r.reduced(9,0).withTrimmedRight(48),title,14,grey);
        label(g,r.reduced(9,0),Str(double(value),std::is_integral_v<T>?0:(hi>100?0:log&&value<1?3:hi>1?2:3)),14,ink,2,true);
        auto bar=r.withHeight(3).withY(r.getBottom()-3).reduced(4,0);box(g,bar,edge,1);
        box(g,bar.withWidth(bar.getWidth()*sat(t)),accent,1);
        auto set=[this,&value,lo,hi](float v){
            if(!std::isfinite(v))return;
            if constexpr(std::is_integral_v<T>)v=std::round(v);
            value=T(std::clamp(v,lo,hi));publish();
        };
        areas.push_back({r,title,[this]{remember();},[=](float x,float){set(log?lo*std::pow(hi/lo,x):mix(lo,hi,x));},
            [this,r,&value,set]{prompt(r,Str(double(value),4),[this,set](Str t){remember();set(t.getFloatValue());});}});
    }
    j::Point<float> at(j::Point<float> pt)const{return {(pt.x-xOffset)/scale,(pt.y-yOffset)/scale};}
    j::Point<float> pointer()const{return at(getMouseXYRelative().toFloat());}
    void mouseMove(const j::MouseEvent& e)override{
        auto pt=at(e.position);Str text;bool slider=false;
        for(auto i=areas.rbegin();i!=areas.rend();++i)if(i->r.contains(pt)){text=i->title;slider=bool(i->move);break;}
        hover=text;setMouseCursor(text.isEmpty()?j::MouseCursor::NormalCursor:slider?j::MouseCursor::LeftRightResizeCursor:j::MouseCursor::PointingHandCursor);
    }
    void mouseDown(const j::MouseEvent& e)override{
        grabKeyboardFocus();auto pt=at(e.position);held={};
        for(auto i=areas.rbegin();i!=areas.rend();++i)if(i->r.contains(pt)){
            held=*i;
            if(e.mods.isPopupMenu()&&held.precise){held.precise();held={};return;}
            if(held.click)held.click();if(held.move)mouseDrag(e);repaint();return;
        }
    }
    void mouseDrag(const j::MouseEvent& e)override{
        if(!held.move)return;auto pt=at(e.position);auto r=held.r;
        held.move(sat((pt.x-r.getX())/r.getWidth()),sat((pt.y-r.getY())/r.getHeight()));
    }
    void mouseUp(const j::MouseEvent&)override{
        if(hostNote&&mouseNote)hostNote(std::exchange(mouseNote,0),0);
        if(mouseNote){if(mouseNote<0)releaseChord(-mouseNote);else live.send({Command::Up,mouseNote});mouseNote=0;}
        held={};repaint();
    }
    void connect(){
        Words options{"Disconnect"};auto ports=j::MidiInput::getAvailableDevices();
        for(auto& info:ports)options.add(info.name);
        menu(options,options.indexOf(port),[this,ports](int index){
            if(input){input->stop();input.reset();}stop();port="MIDI input";
            if(!index)return;
            input=j::MidiInput::openDevice(ports[index-1].identifier,&live);
            if(input){port=ports[index-1].name;input->start();say("Listening to "+port);}
            else say("Could not open the selected MIDI port.");
        });
    }
    void choose(Str title,Str wildcard,bool writing,j::File path,std::function<void(j::File)> done){
        chooser=std::make_unique<j::FileChooser>(title,path,wildcard);
        auto flags=writing?j::FileBrowserComponent::saveMode|j::FileBrowserComponent::warnAboutOverwriting:j::FileBrowserComponent::openMode;
        chooser->launchAsync(flags|j::FileBrowserComponent::canSelectFiles,
            [safe=j::Component::SafePointer<Panel>(this),done](auto& f){if(safe && f.getResult()!=j::File())done(f.getResult());});
    }
    void save(bool audio){
        auto ext=audio?".wav":".vsg";
        choose(audio?"Bounce the recorded take":"Save sound and take",Str("*")+ext,true,
            home.getChildFile(j::File::createLegalFileName(state.sound.name)+ext),[this,audio,ext](j::File f){
                f=f.withFileExtension(ext);
                bool ok=audio?wav(f,state):saveSession(f,state);
                say(ok?"Saved "+f.getFileName():"Could not write this file. Check the take and destination.");
            });
    }
    void recall(j::File f){
        auto open=std::make_unique<Session>();
        if(!loadSession(f,*open)){say("Could not read this session. The current sound is unchanged.");return;}
        remember();stop();state=std::move(*open);selected=-1;publish();say("Restored "+f.getFileName());
    }
    void load(){choose("Open a Singularity session","*.vsg",false,home,[this](auto f){recall(f);});}
    void import(j::File f,int index){
        int root=p().slot[index].root;auto clip=importClip(f,root);
        if(!clip){say("Choose mono or stereo audio, up to 576,000 frames. Try a shorter WAV.");return;}
        remember();slot=index;auto& a=p().slot[slot];
        state.sound.assets.samples[slot]=clip;state.sound.assets.zones[slot].root=root;
        if(a.kind!=Multi && a.kind!=Granular && a.kind!=Spectral)a.kind=Sample;
        if(a.level==0)a.level=.48f;
        publish();say("Loaded "+f.getFileName()+" into "+letter(index)+". Root "+pitchLabel(root)+".");
    }
    void openSample(){choose("Load a recording","*.wav;*.aif;*.aiff;*.flac;*.ogg",false,home,[this,i=slot](auto f){import(f,i);});}
    bool isInterestedInFileDrag(const Words& files)override{return !building && files.size()==1;}
    void filesDropped(const Words& files,int x,int y)override{
        auto f=j::File(files[0]);if(f.hasFileExtension("vsg")){recall(f);return;}
        auto pt=at({float(x),float(y)});
        int target=page==0 && pt.y>126 && pt.y<270?std::clamp(int((pt.x-24)/286),0,3):slot;
        import(f,target);
    }
    void top(G& g){
        box(g,{0,0,W,66},card,0);
        for(int i=0;i<5;++i){
            float x=27+i*6.f,h=6+19*std::abs(sine(i*.16f+.02f));
            box(g,{x,33-h/2,3.6f,h},i%2?violet:mint,1.8f);
        }
        label(g,{68,9,154,46},"Singularity",27,ink,1,true);
        button(g,{218,16,34,34},"<",[this]{cycleSound(-1);});
        button(g,{258,16,246,34},state.sound.name,[this]{page=6;},true,violet);
        button(g,{510,16,34,34},">",[this]{cycleSound(1);});
        button(g,{568,16,46,34},alternate?"B / A":"A / B",[this]{
            remember();std::swap(state.sound,compare);alternate=!alternate;publish();
        },alternate,mint);
        button(g,{620,16,65,34},"Copy",[this]{compare=state.sound;say("Copied this sound to the other comparison slot.");});
        button(g,{699,16,62,34},"Undo",[this]{changeTime(false);});
        button(g,{767,16,62,34},"Redo",[this]{changeTime(true);});
        button(g,{845,16,85,34},"Open",[this]{load();});
        button(g,{936,16,84,34},"Save",[this]{save(false);});
        if(applyPatch)button(g,{1026,16,130,34},"Apply to track",applyPatch,true,mint);else button(g,{1026,16,130,34},"Bounce WAV",[this]{save(true);},true,mint);
        const Words tabs{"Synth","Source editor","Modulation","Routing","Effects","Sequencer","Presets"};
        float left=24;
        for(int i=0;i<tabs.size();++i){if(monitorPatch&&i==5)continue;
            float width=i==1||i==2?133.f:i==5?123.f:94.f;
            Rect r{left,73,width,40};label(g,r,tabs[i],16,page==i?ink:grey,0,true);
            if(page==i)box(g,{left+10,111,width-20,3},violet,2);
            hit(r,tabs[i],[this,i]{page=i;});left+=width+3;
        }
        if(!monitorPatch)control(g,{968,77,188,31},"Transpose",p().transpose,-24,24,violet);
        button(g,{847,77,111,31},p().roles?"Roles on":"Roles off",[this]{remember();p().roles^=1;publish();},p().roles,mint);
        if(monitorPatch)label(g,{968,77,188,31},"Vortex project pitch",15,grey,0);
        line(g,24,116,1156,116,edge);
    }
    void cycleSound(int step){
        for(int i=0;i<sounds.size();++i)if(sounds[i].name==state.sound.name){
            chooseSound((i+step+int(sounds.size()))%int(sounds.size()));return;
        }chooseSound(0);
    }
    void trace(G& g,Rect area,const Slot& source,int index,Color c){
        box(g,area,bg,4);line(g,area.getX(),area.getCentreY(),area.getRight(),area.getCentreY(),edge);
        j::Path path;auto& assets=state.sound.assets;auto& s=*assets.samples[index];
        Osc osc;osc.phase=source.phase;uint32_t seed=757;
        for(int i=0;i<256;++i){
            float x=i/255.f;
            float y=(source.kind==Sample||source.kind==Granular||source.kind==Multi)?
                s.at(x*(s.audio.size()-2)):osc.run(source,assets,index,index,375,48000,0,source.colour,seed);
            float py=area.getCentreY()-std::clamp(y,-1.f,1.f)*area.getHeight()*.43f;
            if(!i)path.startNewSubPath(area.getX(),py);else path.lineTo(area.getX()+area.getWidth()*x,py);
        }
        g.setColour(c);g.strokePath(path,j::PathStrokeType(1.7f));
    }
    void synth(G& g){
        for(int i=0;i<4;++i){
            float x=24+285.f*i;auto& a=p().slot[i];auto c=shades[i];Rect r{x,130,277,148};
            box(g,r,card,10);if(i==slot){g.setColour(c);g.drawRoundedRectangle(r,10,1.4f);}
            hit(r,"Source "+letter(i),[this,i]{slot=i;env=p().slot[i].env;});
            label(g,{x+13,137,30,29},letter(i),21,c,1,true);
            pick(g,{x+42,138,155,28},"",a.kind,modes,c);
            button(g,{x+204,138,62,28},"Edit",[this,i]{slot=i;page=1;});
            trace(g,{x+12,174,253,54},a,i,c.withAlpha(a.level>0?1.f:.42f));
            control(g,{x+12,236,118,31},"Level",a.level,0,1,c);
            pick(g,{x+137,236,128,31},"",a.role,roleNames,c);
        }
        auto& s=p().slot[slot];auto c=shades[slot];
        box(g,{24,292,707,224},card,10);box(g,{745,292,411,224},card,10);
        label(g,{40,302,174,30},"Source "+letter(slot),19,c,1,true);
        button(g,{201,302,100,29},"Load audio",[this]{openSample();});
        if(s.kind==Analog)pick(g,{309,302,164,29},"",s.wave,{"Sine","Triangle","Saw up","Saw down","Square","Pulse"},c);
        pick(g,{481,302,110,29},"",s.bus,{"Filter 1","Filter 2","Filter 3","Filter 4","Direct"},c);
        pick(g,{600,302,114,29},"",s.env,{"Env 1","Env 2","Env 3","Env 4","Env 5","Env 6","Env 7","Env 8"},c);
        auto pos=[](int j){return Rect{40+(j%4)*170.f,345+(j/4)*54.f,161,40};};
        control(g,pos(0),"Tune",s.coarse,-36,36,c);control(g,pos(1),"Fine",s.fine,-100,100,c);
        control(g,pos(2),"Pan",s.pan,-1,1,c);control(g,pos(3),"Velocity",s.velocity,0,1,c);
        control(g,pos(4),"Unison",s.unison,1,16,c);control(g,pos(5),"Detune",s.detune,0,1,c);
        control(g,pos(6),"Width",s.width,0,1,c);control(g,pos(7),"Drift",s.drift,0,1,c);
        control(g,pos(8),"Tracking",s.track,0,2,c);
        if(s.kind==Multi)control(g,pos(9),"Zone root",state.sound.assets.zones[slot].root,0,127,c);
        else if(s.kind==Sample||s.kind==Granular||s.kind==Spectral)control(g,pos(9),"Root",s.root,0,127,c);
        else control(g,pos(9),"Phase",s.phase,0,1,c);
        if(s.kind==Sample||s.kind==Multi)pick(g,pos(10),"",s.mode,{"Once","Loop","Reverse","Ping-pong"},c);
        else if(s.kind==Analog&&s.wave!=5)control(g,pos(10),"Gain",s.level,0,1,c);
        else control(g,pos(10),s.kind==Granular?"Position":s.kind==Operators?"Index":s.kind==Table?"Scan":s.kind==Analog?"Pulse":"Colour",s.colour,0,1,c);
        button(g,pos(11),"Source editor",[this]{page=1;},true,c);
        auto& e=p().env[s.env];
        label(g,{762,301,230,31},"Envelope "+Str(s.env+1),19,ink,1,true);
        float times=e.attack+e.decay+e.release+1;
        float x1=764+365*e.attack/times,x2=x1+365*e.decay/times,x3=x2+365/times,y=396-50*e.sustain;
        line(g,764,396,1136,396,edge);line(g,764,396,x1,346,c,2);line(g,x1,346,x2,y,c,2);
        line(g,x2,y,x3,y,c,2);line(g,x3,y,1129,396,c,2);
        control(g,{762,409,182,40},"Attack",e.attack,.001f,12,c,true);control(g,{954,409,184,40},"Decay",e.decay,.001f,12,c,true);
        control(g,{762,461,182,40},"Sustain",e.sustain,0,1,c);control(g,{954,461,184,40},"Release",e.release,.001f,12,c,true);
    }
    void bars(G& g,Rect r,float* values,int n,bool bipolar,bool rebuild,Color c){
        box(g,r,bg);
        float step=r.getWidth()/n;
        for(int i=0;i<n;++i){
            float h=values[i]*r.getHeight()*(bipolar?.5f:1.f);
            float y=bipolar?r.getCentreY():r.getBottom();
            box(g,{r.getX()+step*i+2,y-std::max(0.f,h),step-4,std::max(1.f,std::abs(h))},i%2?c.withAlpha(.73f):c,2);
        }
        if(bipolar)line(g,r.getX(),r.getCentreY(),r.getRight(),r.getCentreY(),edge);
        areas.push_back({r,"Draw values",[this]{remember();},[=,this](float x,float y){
            values[std::min(n-1,int(x*n))]=bipolar?1-2*y:1-y;
            if(rebuild)state.sound.rebuild();publish();
        }});
    }
    void tableMenu(){
        menu({"Import cycle WAV","Export 8 frames","Saw sweep","Odd partials","Vowel sweep","Organ","Seeded dust","Reverse frame order","Reset frame"},-1,[this](int method){
            if(!method){
                choose("Open a mono table of 1 or 8 cycles","*.wav",false,home,[this](auto f){
                    Wave next;
                    if(!importTable(f,next)){say("Choose a mono WAV with 2,048 or 16,384 frames.");return;}
                    remember();state.sound.wave=next;state.sound.rebuild();publish();say("Imported 32 harmonics per cycle.");
                });
            }else if(method==1){
                choose("Save 8 x 2048 mono frames","*.wav",true,home.getChildFile("Table.wav"),[this](auto f){
                    say(exportTable(f.withFileExtension(".wav"),*state.sound.assets.table)?"Saved eight mono cycles.":"Could not write the table.");
                });
            }else{
                remember();auto& w=state.sound.wave;
                if(method==7){std::reverse(w.amp.begin(),w.amp.end());std::reverse(w.phase.begin(),w.phase.end());}
                else if(method==8){w.amp[frame]={1};w.phase[frame]={};}
                else generate(w,method-2,53471);
                state.sound.rebuild();publish();
            }
        });
    }
    void sourceEditor(G& g){
        auto& s=p().slot[slot];auto& asset=state.sound.assets;auto c=shades[slot];
        box(g,{24,130,1132,386},card,10);
        for(int i=0;i<4;++i)button(g,{40+46.f*i,144,38,30},letter(i),[this,i]{slot=i;},i==slot,shades[i]);
        pick(g,{235,144,192,30},"",s.kind,modes,c);control(g,{438,144,158,30},"Level",s.level,0,1,c);
        button(g,{607,144,142,30},"Load audio",[this]{openSample();});
        button(g,{990,144,148,30},"Back to synth",[this]{page=0;});
        if(s.kind==Table || s.kind==Additive){
            bool table=s.kind==Table;auto& w=state.sound.wave;
            if(table){
                button(g,{761,144,209,30},"Table tools",[this]{tableMenu();},true,c);
                for(int i=0;i<frames;++i)button(g,{40+i*43.f,190,37,31},Str(i+1),[this,i]{
                    frame=i;remember();p().slot[slot].colour=float(i)/(frames-1);publish();
                },i==frame,c);
                button(g,{393,190,110,31},phases?"Phase":"Amplitude",[this]{phases=!phases;},phases,c);
                button(g,{513,190,141,31},"Copy to next",[this]{
                    remember();auto& w=state.sound.wave;auto dest=(frame+1)%frames;w.amp[dest]=w.amp[frame];w.phase[dest]=w.phase[frame];
                    state.sound.rebuild();publish();
                });
                button(g,{663,190,136,31},"From sample",[this]{
                    remember();state.sound.wave.amp=state.sound.assets.samples[slot]->spectrum;state.sound.wave.phase={};state.sound.rebuild();publish();
                });
            }else label(g,{40,188,640,32},"Partial levels   /   Drag to draw a spectrum",17,ink);
            control(g,{816,190,322,31},table?"Scan":"High partial damping",s.colour,0,1,c);
            float* ptr=table?(phases?w.phase[frame].data():w.amp[frame].data()):s.partial.data();
            bars(g,{40,236,766,176},ptr,harmonics,table&&phases,table,c);
            trace(g,{816,236,322,176},s,slot,c);
        }else if(s.kind==Operators){
            button(g,{761,144,209,30},s.frequencyMod?"Frequency modulation":"Phase modulation",[this,&s]{
                remember();s.frequencyMod=s.frequencyMod>0?0.f:1.f;publish();
            },s.frequencyMod!=0,c);
            for(int i=0;i<6;++i){
                float y=190+i*38.f;auto& op=s.op[i];label(g,{40,y,64,31},"Op "+Str(i+1),15,c,1,true);
                control(g,{106,y,179,31},"Ratio",op.ratio,.01f,32,c,true);
                control(g,{295,y,171,31},"Level",op.index,0,4,c);
                control(g,{476,y,167,31},"Feedback",op.feedback,0,.95f,c);
                control(g,{653,y,155,31},"Decay",op.decay,0,40,c);
                Words choices{"Output"};for(int k=0;k<i;++k)choices.add("Operator "+Str(k+1));
                if(i)pick(g,{818,y,154,31},"",op.target,choices,c);
                else label(g,{828,y,131,31},"Output",15,grey);
            }
            control(g,{981,190,157,31},"Index",s.colour,0,1,c);trace(g,{981,229,157,178},s,slot,c);
        }else if(s.kind==Multi){
            for(int i=0;i<4;++i){
                auto& z=asset.zones[i];float y=192+i*55.f;
                label(g,{41,y,93,42},"Sample "+letter(i),15,shades[i],1,true);
                control(g,{140,y,157,42},"Low",z.low,0,z.high,c);control(g,{309,y,157,42},"High",z.high,z.low,127,c);
                control(g,{478,y,158,42},"Velocity min",z.soft,0,z.loud,c);
                control(g,{648,y,158,42},"Velocity max",z.loud,z.soft,127,c);
                control(g,{818,y,157,42},"Root",z.root,0,127,c);
                button(g,{987,y,150,42},"Replace "+letter(i),[this,i]{
                    choose("Replace zone sample","*.wav;*.flac;*.aiff",false,home,[this,i](auto f){
                        auto clip=importClip(f,state.sound.assets.zones[i].root);if(!clip){say("Sample not supported.");return;}
                        remember();state.sound.assets.samples[i]=clip;publish();
                    });
                });
            }
        }else{
            trace(g,{40,190,1098,150},s,slot,c);
            if(s.kind==Analog){
                pick(g,{40,357,211,41},"",s.wave,{"Sine","Triangle","Saw up","Saw down","Square","Pulse"},c);
                if(s.wave==5)control(g,{261,357,206,41},"Pulse width",s.colour,0,1,c);
                control(g,{477,357,207,41},"Start phase",s.phase,0,1,c);
                control(g,{694,357,207,41},"Drift",s.drift,0,1,c);
            }else if(s.kind==Sample){
                control(g,{40,357,247,41},"Start",s.begin,0,s.end-.001f,c);
                control(g,{301,357,247,41},"End",s.end,s.begin+.001f,1,c);
                control(g,{562,357,247,41},"Root note",s.root,0,127,c);
                pick(g,{823,357,315,41},"",s.mode,{"Once","Crossfade loop","Reverse loop","Ping-pong"},c);
                for(float v:{s.begin,s.end})line(g,40+1098*v,190,40+1098*v,340,c,2);
            }else{
                control(g,{40,357,247,41},"Position",s.colour,0,1,c);
                if(s.kind==Granular){
                    control(g,{301,357,247,41},"Grain seconds",s.grain,.005f,.7f,c,true);
                    control(g,{562,357,247,41},"Spray",s.spray,0,1,c);
                    control(g,{823,357,315,41},"Root note",s.root,0,127,c);
                }else button(g,{301,357,247,41},"Reanalyse at root",[this]{
                    auto d=std::make_shared<SampleData>(*state.sound.assets.samples[slot]);analyse(*d,p().slot[slot].root);
                    remember();state.sound.assets.samples[slot]=d;publish();
                });
            }
        }
        for(int i=0;i<3;++i){
            float x=40+i*369.f;auto& w=s.warp[i];label(g,{x,427,174,25},"Warp "+Str(i+1),14,grey,1,true);
            pick(g,{x,458,184,40},"",w.type,{"Off","Saturate","Fold","Rectify","Quantize","Ring","Amplitude"},c);
            control(g,{x+193,458,160,40},"Amount",w.amount,0,1,c);
        }
    }
    void mod(G& g){
        Words sources{"Velocity","Key","Position","Order","Trigger","Interval","Role","Times","Random","Wheel","Pressure","Slide","Bend","Age"};
        for(auto& name:Words{"LFO","Envelope","Step","Hold","Curve","Macro"}){
            int count=name=="Macro"?16:name=="LFO"||name=="Envelope"?8:4;
            for(int i=0;i<count;++i)sources.add(name+" "+Str(i+1));
        }
        Words targets{"Level A","Level B","Level C","Level D","Colour A","Colour B","Colour C","Colour D","Pitch","Filter","Pan","Gain"};
        box(g,{24,130,648,386},card,10);box(g,{686,130,470,386},card,10);
        label(g,{40,140,207,31},"Modulation matrix",19,ink,1,true);
        for(int i=0;i<6;++i)button(g,{365+i*49.f,144,42,27},Str(i+1),[this,i]{bank=i;},i==bank);
        for(int i=0;i<8;++i){
            float y=182+i*40.f;auto& link=p().link[bank*8+i];
            pick(g,{40,y,167,32},"",link.source,sources);pick(g,{215,y,155,32},"",link.dest,targets,violet);
            control(g,{379,y,209,32},"Depth",link.amount,-4,4,violet);
            button(g,{597,y,58,32},"Clear",[this,&link]{remember();link={};publish();});
        }
        auto& l=p().lfo[lfo];auto& seq=p().curve[curve];
        pick(g,{702,144,133,32},"",lfo,{"LFO 1","LFO 2","LFO 3","LFO 4","LFO 5","LFO 6","LFO 7","LFO 8"});
        pick(g,{844,144,174,32},"",l.shape,{"Sine","Triangle","Ramp","Square"});
        button(g,{1028,144,111,32},l.sync?"Sync":"Free",[this,&l]{remember();l.sync^=1;publish();},l.sync,mint);
        control(g,{702,187,212,35},l.sync?"Per beat":"Rate Hz",l.rate,.01f,32,mint,true);
        control(g,{924,187,215,35},"Hold "+Str(lfo%4+1)+" Hz",p().randomRate[lfo%4],.01f,32,gold,true);
        pick(g,{702,244,139,34},"",curve,{"Step 1","Step 2","Step 3","Step 4","Curve 1","Curve 2","Curve 3","Curve 4"},violet);
        control(g,{850,244,129,34},"Length",seq.steps,1,16,violet);
        control(g,{989,244,150,34},"Per beat",seq.rate,.01f,32,violet,true);
        bars(g,{702,291,437,171},seq.value.data(),seq.steps,true,false,violet);
        label(g,{702,469,437,31},curve<4?"Drag across the steps. Each note starts at step 1.":"Drag to draw. Values glide between steps.",14,grey);
    }
    void routing(G& g){
        for(int i=0;i<4;++i){
            float x=24+285.f*i;auto& b=p().bus[i];auto c=shades[i];
            box(g,{x,130,277,386},card,10);
            label(g,{x+15,143,114,32},"Filter "+Str(i+1),19,c,1,true);
            pick(g,{x+120,143,141,32},"",b.type,{"Bypass","Low pass","High pass","Band pass","Notch","Peak"},c);
            control(g,{x+15,187,246,34},"Cutoff Hz",b.cutoff,20,22000,c,true);
            control(g,{x+15,231,246,34},"Resonance",b.resonance,0,1,c);
            control(g,{x+15,275,119,34},"Drive",b.drive,0,1,c);
            control(g,{x+142,275,119,34},"Level",b.level,0,1,c);
            pick(g,{x+15,319,246,34},"",b.send,{"Effects send 1","Effects send 2","Effects send 3"},c);
            line(g,x+15,366,x+261,366,edge);
            auto& e=p().extra[i];label(g,{x+15,375,104,32},(i<2?"Sub ":"Noise ")+Str(i%2+1),17,ink,1,true);
            pick(g,{x+113,375,148,32},"",e.shape,i<2?Words{"Sine","Triangle","Saw up","Saw down","Square","Pulse"}:Words{"White","Dark","Bright","Digital","Impulse"},c);
            control(g,{x+15,418,246,34},"Gain",e.gain,0,1,c);
            if(i<2)control(g,{x+15,462,246,34},"Semitones",e.tune,-36,36,c);
            else label(g,{x+15,462,246,34},"Into filter 1",14,grey);
        }
    }
    void blend(G& g){
        auto& s=state.sound;box(g,{24,130,1132,386},card,10);
        label(g,{43,145,279,31},"Morph",21,ink,1,true);
        button(g,{45,195,252,37},"Fill all from current",[this]{
            remember();for(int i=0;i<4;++i)captureScene(state.sound,i);publish();say("Edit your sound, then store it in one corner.");
        });
        for(int i=0;i<4;++i){
            float y=248+i*51.f;
            button(g,{45,y,122,38},"Store "+Str(i+1),[this,i]{
                remember();captureScene(state.sound,i);publish();say("Stored corner "+Str(i+1)+".");
            },s.defined&(1<<i),shades[i]);
            button(g,{176,y,121,38},"Recall "+Str(i+1),[this,i]{
                auto& s=state.sound;if(!(s.defined&(1<<i))){say("Store this corner first.");return;}
                remember();auto original=s;
                for(int k=0;k<4;++k)if(!(s.defined&(1<<k)))captureScene(s,k);
                morph(s,float(i%2),float(i/2));s.defined=original.defined;publish();
            });
        }
        Rect r{324,157,490,319};box(g,r,bg,8);
        for(int j=1;j<8;++j){
            float u=r.getX()+j*r.getWidth()/8,v=r.getY()+j*r.getHeight()/8;
            line(g,u,r.getY(),u,r.getBottom(),edge.withAlpha(.58f));line(g,r.getX(),v,r.getRight(),v,edge.withAlpha(.58f));
        }
        for(int i=0;i<4;++i)label(g,{335+436.f*(i%2),167+268.f*(i/2),32,29},Str(i+1),21,shades[i],0,true);
        float x=r.getX()+s.x*r.getWidth(),y=r.getY()+s.y*r.getHeight();
        g.setColour(violet.withAlpha(.22f));g.fillEllipse(x-22,y-22,44,44);g.setColour(mint);g.fillEllipse(x-9,y-9,18,18);
        if(s.defined==15)areas.push_back({r,"Morph",[this]{remember();},[this](float x,float y){morph(state.sound,x,y);publish();}});
        else label(g,{348,226,440,38},"Store four corners to start blending.",17,ink,0,true);
        label(g,{841,194,283,33},"Hold these settings",18,ink,1,true);
        for(int i=0;i<6;++i){
            button(g,{841,238+i*41.f,294,32},i<4?"Lock source "+letter(i):i==4?Str("Lock filters"):Str("Lock effects"),
                [this,i]{remember();state.sound.locks^=1<<i;publish();},s.locks&(1<<i),mint);
        }
        button(g,{958,144,177,31},"Back to effects",[this]{morphPage=false;});
        label(g,{45,480,1060,25},"Blend level, pan, width, detune, colour, filters and effects. Pitch and sample assignments stay fixed.",14,grey);
    }
    void effects(G& g){
        if(morphPage){blend(g);return;}
        auto& f=p().fx;
        const Words names{"Stereo sends","Echo and space","Master","Performance"};
        for(int i=0;i<4;++i){
            float x=24+i*285.f;box(g,{x,130,277,386},card,10);label(g,{x+16,143,241,34},names[i],19,shades[i],1,true);
        }
        auto r=[](int col,int row){return Rect{40+col*285.f,190+row*51.f,245,39};};
        for(int i=0;i<3;++i)control(g,r(0,i),"Send "+Str(i+1),f.wet[i]);
        control(g,r(0,3),"Chorus",f.chorus);control(g,r(0,4),"Stereo width",f.width,0,2);
        button(g,r(0,5),f.bypass?"Dry only":"Effects on",[this,&f]{remember();f.bypass^=1;publish();},!f.bypass,mint);
        control(g,r(1,0),"Delay",f.delay,0,1,violet);control(g,r(1,1),"Beats",f.time,.03125f,4,violet);
        control(g,r(1,2),"Feedback",f.feedback,0,.94f,violet);control(g,r(1,3),"Room",f.room,0,1,violet);
        control(g,r(1,4),"Decay",f.size,0,.98f,violet);
        if(monitorPatch)label(g,r(1,5),"Synced to Vortex tempo",15,mint);
        else control(g,r(1,5),"BPM",p().bpm,40,240,violet);
        control(g,r(2,0),"Tilt",f.colour,0,1,gold);control(g,r(2,1),"Drive",f.drive,0,1,gold);
        control(g,r(2,2),"Compression",f.compress,0,1,gold);control(g,r(2,3),"Output",f.output,0,1.5f,gold);
        label(g,r(2,4),"Peak protection always on",15,grey);button(g,r(2,5),"Morph",[this]{morphPage=true;},true,gold);
        button(g,r(3,0),p().mono?"Mono":"Polyphonic",[this]{remember();p().mono^=1;publish();},p().mono,rose);
        if(p().mono)control(g,r(3,1),"Glide",p().glide,0,4,rose);else control(g,r(3,1),"Polyphony",p().poly,1,128,rose);
        control(g,r(3,2),"Pitch bend",p().bendRange,1,48,rose);
        label(g,r(3,3),"Unison limit   "+Str(live.budget.load())+" per slot",16,ink);
        label(g,r(3,4),Str(live.stolen.load())+" voice steals",15,grey);
        button(g,r(3,5),"Reset Times",[this]{if(hostReset)hostReset();passes.fill(0);say("Next chord triggers start at T1.");});
    }
    void pattern(G& g){
        auto& pat=state.sound.pattern;box(g,{24,130,1132,386},card,10);
        label(g,{42,144,296,34},"Arpeggio",21,ink,1,true);
        label(g,{273,144,434,34},"C    /    G over B    /    Am    /    F",16,grey);
        button(g,{726,144,183,34},"Back to take",[this]{patternPage=false;});
        button(g,{921,144,214,34},"Print and play",[this]{
            auto next=printPattern(state.sound.pattern,p().bpm);
            if(!next.count){say("The pattern has no active steps.");return;}
            stop();remember();state.song=next;selected=-1;patternPage=false;publish();listen();
            say("Printed "+Str(next.count)+" editable notes. Undo restores your previous take.");
        },true,mint);
        control(g,{43,195,153,37},"BPM",p().bpm,40,240);
        button(g,{208,195,141,37},"1/"+Str(pat.division),[this]{menu({"1/4","1/8","1/16","1/32"},-1,[this](int n){
            remember();state.sound.pattern.division=4<<n;publish();
        });});
        pick(g,{361,195,204,37},"",pat.order,{"Up","Down","Up and down","Skip"});
        control(g,{577,195,157,37},"Swing",pat.swing,0,.6f);
        control(g,{746,195,172,37},"Gate",pat.gate,.05f,1.8f);
        control(g,{930,195,205,37},"Repeats",pat.repeats,1,16);
        label(g,{43,247,574,32},"Velocity per step. Drag to zero to add a rest.",15,grey);
        button(g,{795,246,340,31},pat.rotate?"Change order each pass":"Keep order each pass",[this,&pat]{
            remember();pat.rotate^=1;publish();
        },pat.rotate,violet);
        bars(g,{43,291,1092,157},pat.velocity.data(),std::min(16,pat.division),false,false,violet);
        label(g,{43,465,1092,32},"Print replaces your take in one undoable step. Each pass keeps its own Times value.",15,grey);
    }
    void seq(G& g){
        if(patternPage){pattern(g);return;}
        auto& song=state.song;box(g,{24,130,1132,386},card,10);
        label(g,{41,140,138,31},"Take",20,ink,1,true);
        button(g,{176,142,154,31},"Arpeggio",[this]{patternPage=true;},true,violet);
        button(g,{745,142,173,31},"Load example",[this]{stop();remember();state.song=example(48000,p().bpm);selected=-1;publish();});
        button(g,{928,142,207,31},"Play selected note",[this]{if(selected>=0)listen(selected);else say("Select a note first.");});
        int lo=127,hi=0;for(int i=0;i<song.count;++i){int key=song.notes[i].hit.key;lo=std::min(lo,key);hi=std::max(hi,key);}
        button(g,{519,142,211,31},"Export written MIDI",[this]{
            choose("Export written MIDI","*.mid",true,home.getChildFile("Performance.mid"),[this](auto f){
                say(exportMidi(f.withFileExtension(".mid"),state)?"Saved MIDI notes. Keep the VSG for roles and expression.":"MIDI export failed. Check the file and note overlap.");
            });
        });
        if(song.moves>0)button(g,{342,142,163,31},"Clear automation",[this]{
            stop();remember();state.song.moves=0;publish();say("Take now follows the live controls.");
        });
        if(!song.count)return;
        int range=std::max(12,hi-lo+1);
        float row=218.f/range,xStep=1030.f/float(song.end());
        box(g,{41,184,1096,222},bg);
        for(int i=0;i<range;++i){
            float y=185+i*row;if(row>=11||((hi-i)%12==0))label(g,{49,y,45,row},pitchLabel(hi-i),12,grey);
            line(g,101,y,1130,y,edge.withAlpha(.44f));
        }
        for(int i=0;i<song.count;++i){
            auto& n=song.notes[i];int k=n.hit.key;
            float y=185+(hi-k)*row,w=std::max(3.f,xStep*n.length);
            // The two G4 voices use different halves of the same row.
            bool stacked=n.hit.count>1;float h=stacked?row*.5f:row;
            if(stacked && n.hit.role==Root)y+=h;
            Rect r{101+xStep*n.start,y,w,std::max(2.f,h-1)};
            box(g,r,i==selected?ink:shades[n.hit.role%4],2);
            hit(r,"Note "+pitchLabel(k),[this,i]{selected=i;});
        }
        if(live.running && live.sr>0){
            float x=101+float(live.position.load())*song.rate/live.sr.load()*xStep;line(g,x,184,x,406,mint,2);
        }
        if(selected>=song.count)selected=-1;
        if(selected<0){label(g,{42,425,1060,44},"Click a note to inspect its role, change pitch or duration, and hear it alone.",16,grey);return;}
        auto& n=song.notes[selected];auto& h=n.hit;
        label(g,{43,416,530,34},pitchLabel(h.key)+"   /   "+roleNames[h.role]+"     Position "+Str(h.rank+1)+"     Attack "+Str(h.order+1)+"     T"+Str(h.pass+1),16,mint,1,true);
        control(g,{43,459,164,38},"Note",h.key,0,127);control(g,{218,459,170,38},"Velocity",h.velocity);
        control(g,{400,459,264,38},"Frames",n.length,1,float(std::max<int64_t>(n.length,song.rate*6)));
        pick(g,{677,459,152,38},"",h.role,{"Plain","Root","Third","Fifth","Seventh","Extension","Custom"});
        button(g,{841,459,132,38},"Previous",[this]{selected=std::max(0,selected-1);});
        button(g,{984,459,151,38},"Next",[this]{selected=std::min(state.song.count-1,selected+1);});
    }
    void refreshPersonal(){
        personal.clear();
        auto entries=home.findChildFiles(j::File::findFiles,false,"*.vsg");
        for(auto& file:entries)if(file.getFileName().containsIgnoreCase(query))personal.add(file);
        personal.sort();presetPage=0;
    }
    void reuse(j::File f){
        auto data=std::make_unique<Session>();
        if(!loadSession(f,*data)){say("Could not open this sound. Your take is unchanged.");return;}
        stop();remember();auto tempo=p().bpm,shift=p().transpose;state.sound=std::move(data->sound);
        p().bpm=tempo;p().transpose=shift;publish();say("Loaded sound only from "+f.getFileName());
    }
    void audition(bool useNew){
        if(useNew&&!proposal)return;
        stop();candidateActive=useNew;
        if(monitorPatch){monitorPatch(useNew?proposal->candidate:state.sound);return;}
        if(useNew){
            auto temp=std::make_unique<Session>(state);temp->sound=proposal->candidate;live.box.publish(*temp);
        }else live.box.publish(state);
        listen();
    }
    void planRecipe(){
        proposal.reset();recipeError.clear();
        try{
            auto result=design(state.sound,slot,recipe);
            if(result.error.isNotEmpty())recipeError=result.error;
            else proposal=std::make_unique<Proposal>(std::move(result));
        }catch(...){recipeError="Could not validate that sound.";}
        if(proposal)audition(true);else{stop();if(monitorPatch)monitorPatch(state.sound);else live.box.publish(state);candidateActive=false;}
    }
    void endRecipe(bool apply){
        stop();
        if(apply&&proposal){remember();state.sound=proposal->candidate;say("Applied "+Str(state.sound.name)+". Undo restores your sound.");page=0;}
        proposal.reset();candidateActive=building=false;recipeError.clear();publish();
    }
    void designer(G& g){
        label(g,{42,20,788,48},"Build from words",28,ink,1,true);
        button(g,{957,25,173,37},"Close",[this]{endRecipe(false);});
        box(g,{41,88,1098,446},card,11);
        label(g,{63,103,1000,39},"Enter a local recipe. Choose one instrument or just describe a change to the current sound.",18,ink);
        button(g,{63,159,839,46},recipe,[this]{
            prompt({63,159,839,46},recipe,[this](Str t){recipe=t.trim().substring(0,150);planRecipe();});
        });
        button(g,{916,159,200,46},"Build and listen",[this]{planRecipe();},true,mint);
        label(g,{64,222,1038,30},"Choose bass, pad, keys, bell, lead, pluck, organ or sample. Sample uses the spectrum of the selected slot.",16,grey);
        label(g,{64,255,1038,30},"Add dark, warm, bright, wide, narrow, dry, wet, slow, short, gritty, clean, moving or soft.",16,grey);
        label(g,{64,288,1038,30},"The local word list works offline. Source, filter and effect locks follow the Morph page.",16,grey);
        line(g,64,339,1116,339,edge);
        if(proposal){
            label(g,{64,354,676,30},proposal->matched,19,mint,1,true);
            label(g,{747,354,368,30},"Peak "+Str(proposal->peak,3)+"    RMS "+Str(proposal->rms,3),16,grey,2);
            button(g,{64,403,243,45},"A   Current sound",[this]{audition(false);},!candidateActive,violet);
            button(g,{321,403,243,45},"B   Preview",[this]{audition(true);},candidateActive,mint);
            button(g,{879,403,236,45},"Keep preview",[this]{endRecipe(true);},true,mint);
        }else label(g,{64,360,1037,47},recipeError.isEmpty()?Str("Try a warm wide pad or a bright short bell."):recipeError,18,recipeError.isEmpty()?ink:rose);
        label(g,{64,468,1037,37},"Play the keyboard or compare the same take. Only Keep preview changes the saved sound.",16,grey);
        button(g,{42,559,179,39},"Stop",[this]{stop();});
        label(g,{244,559,839,39},"A W S E D F T G Y H U J K   /   Z and X play chords.   /   Escape cancels.",15,grey);
        if(proposal)for(int i=0;i<4;++i){
            float x=42+i*278.f;auto& s=proposal->candidate.patch.slot[i];
            box(g,{x,628,262,113},card);
            label(g,{x+15,639,232,34},letter(i)+"   "+modes[s.kind],17,shades[i],1,true);
            label(g,{x+15,687,232,34},"Level "+Str(s.level,2)+"    Unison "+Str(s.unison),16,ink);
        }
    }
    void presets(G& g){
        box(g,{24,130,1132,386},card,10);
        button(g,{43,144,135,33},"Studies",[this]{localTab=false;},!localTab,violet);
        button(g,{190,144,140,33},"My sounds",[this]{localTab=true;refreshPersonal();},localTab,mint);
        button(g,{759,144,175,33},"Build from words",[this]{stop();building=true;},true,mint);
        button(g,{342,144,302,33},query.isEmpty()?Str("Search name or category"):query,[this]{
            prompt({342,144,302,33},query,[this](Str q){query=q;if(localTab)refreshPersonal();});
        });
        button(g,{656,144,91,33},"Clear",[this]{query.clear();if(localTab)refreshPersonal();});
        button(g,{946,144,190,33},"Rename sound",[this]{
            prompt({946,144,190,33},state.sound.name,[this](Str t){if(t.trim().isNotEmpty()){remember();state.sound.name=t.toStdString();}});
        });
        if(localTab){
            int start=presetPage*12;
            for(int i=0;i<12 && i+start<personal.size();++i){
                j::File file=personal[start+i];
                button(g,{42+(i/6)*554.f,193+43.f*(i%6),540,37},file.getFileNameWithoutExtension(),[this,file]{reuse(file);});
            }
            if(personal.isEmpty())label(g,{44,260,1070,65},"Save a VSG file in Sessions to see it here. Click My sounds to refresh.",17,grey);
            label(g,{43,458,810,39},"Click a file to use its sound with your current take. Open restores the complete session.",15,mint);
            if(start>0)button(g,{872,459,122,36},"Previous",[this]{--presetPage;});
            if(start+12<personal.size())button(g,{1005,459,128,36},"Next",[this]{++presetPage;});
            return;
        }
        int pos=0;
        for(int i=0;i<sounds.size();++i){
            auto& s=sounds[i];if(query.isNotEmpty()&&!Str(s.name+" "+s.category+" "+s.description).containsIgnoreCase(query))continue;
            float x=42+(pos/6)*554.f,y=193+43.f*(pos%6);++pos;
            Rect r{x,y,540,37};bool same=s.name==state.sound.name;
            box(g,r,same?violet:tile);
            label(g,r.reduced(14,0),s.name,16,same?bg:ink,1,true);label(g,r.reduced(14,0),s.category,15,same?bg:grey,2);
            hit(r,s.name,[this,i]{chooseSound(i);});
        }
        label(g,{43,458,1083,39},state.sound.description,16,mint);
    }
    void bottom(G& g){
        button(g,{24,532,101,44},macroBank?"9 - 16":"1 - 8",[this]{macroBank^=1;});
        for(int i=0;i<8;++i){
            int index=macroBank*8+i;
            control(g,{135+i*128.5f,532,121.5f,44},"M "+Str(index+1),p().macro[index],0,1,violet);
        }
        box(g,{24,593,1132,152},card,10);
        if(hostNote){
            button(g,{39,607,138,33},"Play / Stop",hostPlay);
            if(hostPanic)button(g,{185,607,88,33},"Panic",[this]{releaseKeys();hostPanic();});
            button(g,{285,607,41,33},"-",[this]{octave=std::max(0,octave-1);});
            label(g,{327,607,76,33},"Oct "+Str(octave),15,ink,0,true);
            button(g,{404,607,41,33},"+",[this]{octave=std::min(7,octave+1);});
            label(g,{455,607,140,33},shift?"Sustaining":"Shift sustain",14,shift?mint:grey,0,true);
            label(g,{603,607,538,33},"Apply to track saves this sound. Closing cancels.",15,mint);
        }else{
        button(g,{39,607,108,33},live.running?"Stop":"Play take",[this]{if(live.running)stop();else listen();},live.running,mint);
        button(g,{155,607,94,33},live.rec?"Finish":"Record",[this]{if(live.rec)live.send({Command::Finish});else{stop();live.send({Command::Record});}},live.rec,rose);
        button(g,{257,607,88,33},"Panic",[this]{stop();});
        button(g,{357,607,146,33},port,[this]{connect();});
        button(g,{518,607,41,33},"-",[this]{octave=std::max(0,octave-1);});
        label(g,{560,607,76,33},"Oct "+Str(octave),15,ink,0,true);
        button(g,{637,607,41,33},"+",[this]{octave=std::min(7,octave+1);});
        label(g,{690,607,131,33},shift?"Sustaining":"Shift sustain",14,shift?mint:grey,0,true);
        for(int i=0;i<4;++i){
            button(g,{825+79.f*i,607,72,33},Words{"Z   C","X   G/B","C   Am","V   F"}[i],[this,i]{mouseNote=-harmony(i);},playing["ZXCV"[i]]!=0,shades[i],true);
        }
        }
        float width=1098.f/21;
        for(int black=0;black<2;++black){
            int white=0;
            for(int i=0;i<36;++i){
                int key=(octave+1)*12+i;
                bool isBlack=j::MidiMessage::isMidiNoteBlack(key);
                if(isBlack==bool(black) && key<=127){
                    Rect r{40+white*width-(black?width*.32f:0),653,black?width*.62f:width-2,black?49.f:78.f};
                    bool heldNow=(i<16&&playing[keyboard[i]]==key)||(hostNote&&mouseNote==key);
                    box(g,r,heldNow?mint:black?bg:Color(0xffe1e1ec),4);
                    if(i<16)label(g,r.removeFromBottom(25),Str::charToString(keyboard[i]),14,black&&!heldNow?ink:bg,0,true);
                    r.setHeight(black?49.f:78.f);
                    hit(r,pitchLabel(key),[this,key]{if(hostNote){hostNote(key,.78f);mouseNote=key;}else mouseNote=trigger(key);},true);
                }
                if(!isBlack)++white;
            }
        }
        label(g,{24,750,723,32},message,14,grey);
        if(monitorPatch)return;
        label(g,{752,750,291,32},live.online?Str(live.sr.load())+" Hz    "+Str(live.buffer.load())+" frames    "+Str(live.active.load())+" voices":"Listening study   /   Offline",14,grey,2);
        box(g,{1056,764,100,5},edge);box(g,{1056,764,100*std::sqrt(peak),5},mint);
    }
    void paint(G& g)override{
        scale=std::min(float(getWidth())/W,float(getHeight())/H);xOffset=(getWidth()-scale*W)/2;yOffset=(getHeight()-scale*H)/2;
        g.fillAll(bg);g.addTransform(j::AffineTransform::scale(scale).translated(xOffset,yOffset));
        areas.clear();if(building){designer(g);return;}top(g);switch(page){
            case 0:synth(g);break;case 1:sourceEditor(g);break;case 2:mod(g);break;case 3:routing(g);break;
            case 4:effects(g);break;case 5:seq(g);break;default:presets(g);
        }bottom(g);
    }
};
}
