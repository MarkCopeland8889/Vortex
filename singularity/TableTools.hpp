#pragma once
#include "Session.hpp"
namespace sg {
// The lab interchange layout uses 8 contiguous 2,048-sample mono cycles, no header samples.
inline bool exportTable(const j::File& path,const Atlas& atlas){
    j::TemporaryFile tmp(path);std::unique_ptr<j::OutputStream> stream=tmp.getFile().createOutputStream();if(!stream)return false;
    auto writer=j::WavAudioFormat{}.createWriterFor(stream,j::AudioFormatWriterOptions{}.withSampleRate(48000).withNumChannels(1).withBitsPerSample(24));
    if(!writer)return false;
    for(auto& frame:atlas.data){
        const float* src[]={frame[5].data(),nullptr};
        if(!writer->writeFromFloatArrays(src,1,cycle))return false;
    }
    writer.reset();return tmp.overwriteTargetFileWithTemporary();
}
inline bool importTable(const j::File& path,Wave& target){
    j::AudioFormatManager formats;formats.registerBasicFormats();
    std::unique_ptr<j::AudioFormatReader> reader(formats.createReaderFor(path));
    if(!reader || reader->numChannels!=1 || (reader->lengthInSamples!=cycle && reader->lengthInSamples!=frames*cycle))return false;
    int count=int(reader->lengthInSamples/cycle);j::AudioBuffer<float> block(1,cycle);
    Wave candidate;
    for(int f=0;f<frames;++f){
        if(!reader->read(&block,0,cycle,(f%count)*cycle,true,false))return false;
        float largest=0;
        for(int h=0;h<harmonics;++h){
            double a=0,b=0;
            for(int i=0;i<cycle;++i){
                double angle=2*std::numbers::pi*(h+1)*i/cycle;float x=block.getSample(0,i);
                if(!std::isfinite(x)||std::abs(x)>4)return false;
                a+=x*std::sin(angle);b+=x*std::cos(angle);
            }
            auto& v=candidate.amp[f][h];v=float(2*std::hypot(a,b)/cycle);largest=std::max(v,largest);
            candidate.phase[f][h]=float(std::atan2(b,a)/(2*std::numbers::pi));
        }
        if(largest>1)for(auto& v:candidate.amp[f])v/=largest;
    }
    target=candidate;return true;
}
inline void generate(Wave& w,int shape,uint32_t seed){
    for(int f=0;f<frames;++f){
        float t=float(f)/(frames-1);
        for(int k=0;k<harmonics;++k){
            auto& a=w.amp[f][k];auto& angle=w.phase[f][k];float i=float(k+1);
            a=0;angle=0;
            switch(shape){
                case 0:a=std::pow(t,.27f*k)/i;break;
                case 1:if(k%2==0)a=std::pow(t,.18f*k)/i;break;
                case 2:a=k==0?.45f:std::exp(-.45f*std::pow(i-(2+12*t),2.f))*.68f;break;
                case 3:a=k==0?.78f:(k==1||k==3||k==5||k==7||k==11||k==15)?t/std::sqrt(i):0;break;
                case 4:a=(k?std::abs(noise(seed))*.48f:1.f)/std::sqrt(i);angle=noise(seed)*t*.5f;break;
            }
        }
    }
}
}
