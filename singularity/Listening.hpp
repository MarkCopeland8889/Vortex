#pragma once
#include "Session.hpp"
namespace sg {
// Render musical gestures from the same performance inputs used by the keyboard.
inline bool listeningReel(j::File dir){
    dir.createDirectory();
    j::String report="sound,start_sec,sample_rate,peak,rms,dc,mono_rms,worst_step,render_ms\n";
    try{
        auto bank=factory();
        constexpr int rate=48000,seconds=6;
        j::TemporaryFile temp(dir.getChildFile("Ten sounds.wav"));
        std::unique_ptr<j::OutputStream> dest=temp.getFile().createOutputStream();check(bool(dest));
        auto out=j::WavAudioFormat{}.createWriterFor(dest,j::AudioFormatWriterOptions{}.withSampleRate(rate).withNumChannels(2).withBitsPerSample(24));
        check(bool(out));j::AudioBuffer<float> block(2,512);
        Engine engine;
        for(int i=0;i<10;++i){
            auto& s=bank[i];
            for(int sr:{44100,48000,96000}){
                engine.prepare(float(sr));engine.configure(s.patch);
                double sum=0,power=0,mono=0,peak=0,step=0;
                Stereo prev{};
                int total=sr==rate?sr*seconds:sr;
                auto before=j::Time::getMillisecondCounterHiRes();
                auto hit=[&](int which,int pass){
                    for(int k=0;k<3;++k)engine.down(s,chord(which,k,pass+1,pass*3+1,pass));
                };
                auto lift=[&](int pass){for(int k=0;k<3;++k)engine.up(pass*3+1+k);};
                for(int pos=0;pos<total;pos+=512){
                    int n=std::min(512,total-pos);
                    for(int k=0;k<n;++k){
                        int frame=pos+k;
                        if(sr==rate){
                            bool slow=i==3||i==5||i==6||i==9;
                            if(slow){
                                if(!frame)hit(2,0);
                                if(frame==2*sr)hit(0,1);
                                if(frame==5*sr/2)lift(0);
                                if(frame==4*sr)lift(1);
                            }else if(s.patch.mono){
                                constexpr int phrase[]={48,55,60,64,62,60,55,52,48};
                                int beat=frame/(sr/2);
                                if(beat<9){
                                    if(frame%(sr/2)==0){
                                        Hit h;h.id=beat+1;h.key=h.root=h.trigger=phrase[beat]+(i==2?12:0);
                                        h.velocity=beat%2?.66f:.86f;engine.down(s,h);
                                    }
                                    if(frame%(sr/2)==sr*2/5)engine.up(beat+1);
                                }
                            }else{
                                constexpr int changes[]={0,1,2,3};
                                if(frame<sr*4 && !(frame%sr))hit(i==7?0:changes[frame/sr],frame/sr);
                                if(frame<sr*4 && frame%sr==sr*4/5)lift(frame/sr);
                            }
                            if(frame%128==0)engine.automate(0,.75f*sat(float(frame)/(4*sr)));
                        }else{
                            if(frame==0||frame==sr/3||frame==sr*2/3){
                                Hit h;h.id=frame+1;h.key=frame==0?36:frame==sr/3?60:91;
                                h.trigger=h.root=h.key;h.velocity=frame==0?.35f:frame==sr/3?.7f:1;
                                engine.down(s,h);
                            }
                            if(frame==sr/4)engine.up(1);if(frame==sr/2)engine.up(sr/3+1);if(frame==sr*9/10)engine.up(sr*2/3+1);
                        }
                        auto x=engine.sample(s);check(std::isfinite(x.l)&&std::isfinite(x.r));
                        peak=std::max({peak,std::abs(double(x.l)),std::abs(double(x.r))});
                        sum+=x.l+x.r;power+=x.l*x.l+x.r*x.r;mono+=.25*(x.l+x.r)*(x.l+x.r);
                        step=std::max({step,std::abs(double(x.l-prev.l)),std::abs(double(x.r-prev.r))});prev=x;
                        float fade=sat(float(total-frame-1)/(.22f*sr));
                        block.setSample(0,k,x.l*fade);block.setSample(1,k,x.r*fade);
                    }
                    if(sr==rate)check(out->writeFromAudioSampleBuffer(block,0,n));
                }
                auto elapsed=j::Time::getMillisecondCounterHiRes()-before;
                auto value=[](double v){return j::String(v,7);};
                report+=j::String(s.name)+","+j::String(i*seconds)+","+j::String(sr)+","+value(peak)+","+value(std::sqrt(power/(2*total)))+","
                    +value(sum/(2*total))+","+value(std::sqrt(mono/total))+","+value(step)+","+value(elapsed)+"\n";
                if(sr==rate)check(std::abs(sum/(2*total))<.001);
                check(peak<=.9501 && peak>.00001 && power>0.00001 && mono>0.000001 && engine.samples==uint64_t(total));
            }
        }
        out.reset();check(temp.overwriteTargetFileWithTemporary());
        return dir.getChildFile("Listening.csv").replaceWithText(report);
    }catch(...){dir.getChildFile("Listening.csv").replaceWithText(report);return false;}
}
}
