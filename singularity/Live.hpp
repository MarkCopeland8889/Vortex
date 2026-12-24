#pragma once
#include "Session.hpp"
#include <juce_audio_devices/juce_audio_devices.h>
#include <atomic>
namespace sg {
// Producer owns back, render thread owns front. Only the owner writes/destroys resources.
struct Snapshot{
    struct Data{Setup setup;Score score;};
    array<Data,3> data{};
    int front=0,back=2;std::atomic<int> middle{1};
    void publish(const Session& s){
        auto& dst=data[back];dst.setup=s.sound;dst.score=s.song;
        back=middle.exchange(back|4,std::memory_order_acq_rel)&3;
    }
    const Data& consume(){
        if(middle.load(std::memory_order_acquire)&4)front=middle.exchange(front,std::memory_order_acq_rel)&3;
        return data[front];
    }
};
template<class T,int N>struct Queue{
    array<T,N> buffer{};std::atomic<int> reader{0},writer{0};
    bool push(const T& v){
        int pos=writer.load(std::memory_order_relaxed),next=(pos+1)%N;
        if(next==reader.load(std::memory_order_acquire))return false;
        buffer[pos]=v;writer.store(next,std::memory_order_release);return true;
    }
    bool pop(T& v){
        int pos=reader.load(std::memory_order_relaxed);
        if(pos==writer.load(std::memory_order_acquire))return false;
        v=buffer[pos];reader.store((pos+1)%N,std::memory_order_release);return true;
    }
};
struct Command{
    enum What{Down,Up,Pedal,Sostenuto,Wheel,Pressure,Slide,Bend,Play,Stop,Record,Finish,Reset,MacroMove} type;
    int index=0;float value=0;Hit hit{};
};
struct Live final:j::AudioIODeviceCallback,j::MidiInputCallback{
    Engine engine;Snapshot box;Queue<Command,512> commands,midi;
    struct Entry{Hit h;int64_t start=0;bool used=false,down=false,sostenuto=false;};
    array<Entry,256> held{};array<bool,16> pedal{},sostenuto{};
    array<array<int,128>,16> keys{};int serial=100000000;
    Player transport;Score playback,capture;
    std::atomic<bool> running{false},rec{false},ready{false},overflow{false},online{false};
    std::atomic<int> active{0},budget{16},stolen{0},sr{0},buffer{0};
    std::atomic<int64_t> position{0};
    std::atomic<float> level{0};
    int rate=48000;bool recording=false;
    std::atomic<bool> emergency{false};
    void send(Command cmd){if(!commands.push(cmd))overflow=emergency=true;}
    void handleIncomingMidiMessage(j::MidiInput*,const j::MidiMessage& m)override{
        int channel=m.getChannel()-1;if(channel<0 || channel>=16)return;
        Command c{Command::Stop,channel};
        if(m.isNoteOnOrOff()){
            c.type=m.isNoteOn()?Command::Down:Command::Up;
            c.hit.channel=channel;c.hit.root=c.hit.trigger=c.hit.key=m.getNoteNumber();c.hit.velocity=m.getFloatVelocity();
        }else if(m.isPitchWheel()){c.type=Command::Bend;c.value=(m.getPitchWheelValue()-8192)/8192.f;}
        else if(m.isChannelPressure()){c.type=Command::Pressure;c.value=m.getChannelPressureValue()/127.f;}
        else if(m.isController()){
            c.value=m.getControllerValue()/127.f;
            switch(m.getControllerNumber()){
                case 64:c.type=Command::Pedal;break;case 66:c.type=Command::Sostenuto;break;
                case 1:c.type=Command::Wheel;break;case 74:c.type=Command::Slide;break;
                case 120:case 123:c.type=Command::Stop;break;default:return;
            }
        }else return;
        if(!midi.push(c))overflow=emergency=true;
    }
    void closeNote(Entry& key){
        if(recording){
            if(capture.count<maxNotes)capture.notes[capture.count++]={key.h,key.start,std::max<int64_t>(1,engine.samples-key.start)};
            else overflow=true;
        }
        key.used=false;
    }
    void finish(){
        if(recording){
            for(auto& e:held)if(e.used)closeNote(e);
            recording=false;ready.store(true,std::memory_order_release);
        }
        rec=false;
    }
    void stop(){
        finish();engine.panic();transport.running=false;
        for(auto& k:held)k.used=false;pedal.fill(false);sostenuto.fill(false);keys={};
    }
    void move(int id,float v){
        if(id>=16 || !recording)engine.automate(id,v);
        if(!recording)return;
        if(capture.moves>=maxMotion){overflow=true;return;}
        capture.motion[capture.moves++]={int64_t(engine.samples),id,v};
    }
    void act(Command c,const Snapshot::Data& data,bool external){
        int ch=c.index;
        switch(c.type){
            case Command::Down:{
                Hit h=c.hit;
                if(external){
                    int& old=keys[ch][h.key];if(old)act({Command::Up,old},data,false);
                    h.id=h.gesture=old=++serial;
                }
                engine.down(data.setup,h);
                if(recording){
                    for(auto& e:held)if(!e.used){e={h,int64_t(engine.samples),true,true,false};return;}
                    overflow=true;
                }
                break;
            }
            case Command::Up:{
                int id=external?std::exchange(keys[ch][c.hit.key],0):c.index;
                if(!id)break;engine.up(id);
                for(auto& e:held)if(e.used && e.h.id==id){
                    e.down=false;if(!pedal[e.h.channel]&&!e.sostenuto)closeNote(e);
                }
                break;
            }
            case Command::Pedal:case Command::Sostenuto:{
                bool value=c.value>=.5f,selective=c.type==Command::Sostenuto;
                bool& flag=selective?sostenuto[ch]:pedal[ch];if(value==flag)break;flag=value;
                engine.pedal(value,selective,ch);
                for(auto& e:held)if(e.used && e.h.channel==ch){
                    if(selective)e.sostenuto=e.down&&value;
                    if(!e.down&&!e.sostenuto&&!pedal[ch])closeNote(e);
                }
                break;
            }
            case Command::Wheel:move(16+ch*4,c.value);break;
            case Command::Pressure:move(17+ch*4,c.value);break;
            case Command::Slide:move(18+ch*4,c.value);break;
            case Command::Bend:move(19+ch*4,c.value);break;
            case Command::MacroMove:move(ch,c.value);break;
            case Command::Play:stop();playback=data.score;transport.start(rate,c.index);break;
            case Command::Record:stop();if(!ready){
                recording=true;capture.count=capture.moves=0;capture.rate=rate;rec=true;
                for(int i=0;i<16;++i)move(i,data.setup.patch.macro[i]);
            }break;
            case Command::Finish:finish();break;
            case Command::Stop:case Command::Reset:stop();break;
        }
    }
    void audioDeviceAboutToStart(j::AudioIODevice* device)override{
        rate=int(device->getCurrentSampleRate());sr=rate;buffer=device->getCurrentBufferSizeSamples();
        engine.prepare(float(rate));online=true;
    }
    void audioDeviceStopped()override{online=false;stop();}
    void audioDeviceIOCallbackWithContext(const float*const*,int,float*const* out,int channels,int count,
                                        const j::AudioIODeviceCallbackContext&)override{
        j::ScopedNoDenormals clean;auto& data=box.consume();engine.configure(data.setup.patch);
        Command cmd{};
        for(int i=0;i<512&&commands.pop(cmd);++i)act(cmd,data,false);
        for(int i=0;i<512&&midi.pop(cmd);++i)act(cmd,data,true);
        if(emergency.exchange(false))stop();
        float peak=0;
        for(int i=0;i<count;++i){
            transport.tick(engine,data.setup,playback);
            Stereo x=engine.sample(data.setup);peak=std::max({peak,std::abs(x.l),std::abs(x.r)});
            for(int k=0;k<channels;++k)if(out[k])out[k][i]=channels==1?.5f*(x.l+x.r):k==0?x.l:k==1?x.r:0;
        }
        if(recording && engine.samples>=uint64_t(rate)*590)finish();
        active=engine.active();
        if(!transport.running && active==0)engine.clearAutomation();
        budget=engine.budget();stolen=engine.steals;level=peak;running=transport.running;
        position=recording?int64_t(engine.samples):transport.frame;
    }
};
}
