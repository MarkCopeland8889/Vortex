#pragma once
#include "Document.hpp"
namespace va {
struct Event {Frame time=0;int key=0;float vel=0;int uid=0;Frame until=0;};
struct Voice {
 int key=0,uid=0,kind=0;Frame offset=0;
 double phase=0,phase2=0,sub=0,pos=0,step=0,drift=0,sampleSpeed=0;
 float level=0,value=0,filter=0,prev=0,releaseStep=0;
 int age=0;uint32 seed=0;bool alive=false;
 void start(const Track& t,const Event& e,double rate){
  *this={};offset=e.time;key=e.key;uid=e.uid;alive=true;kind=t.sound;value=e.vel;
  if(kind==kit)kind=key<=36?kick:(key==38||key==40||key==37)?snare:hats;
  seed=1+(uint32)key*331;step=std::min(.46,MidiMessage::getMidiNoteInHertz(key)/rate);
  drift=std::min(.47,step*std::pow(2.,t.detune/12.));
  if(t.sample)sampleSpeed=t.sample->rate/rate*std::pow(2.,(key-t.root)/12.);
 }
 void off(float amount,double rate){
  if(kind>=kick&&kind<=hats)return;
  releaseStep=std::max(.0000001f,float(level/std::max(2.,amount*rate)));
 }
 static float saw(double x,double dt){
  double y=x*2-1;
  if(x<dt){double f=x/dt;y+=(1-f)*(1-f);}
  if(x>1-dt){double f=(x-1)/dt;y-=(1+f)*(1+f);}
  return float(y);
 }
 float tick(const Track& t,double rate,float cutoff){
  if(!alive)return 0;
  double sec=age++/rate;
  seed=seed*1664525u+1013904223u;
  float noise=(float)(int32)seed/2147483648.f;
  if(kind>=kick&&kind<=hats){
   if(sec>.75){alive=false;return 0;}
   auto high=noise-prev;prev=noise;
   if(kind==kick)return value*float(.83*std::sin(tau*((42+16*t.tone)*sec+2.12*(1-std::exp(-sec*52))))*std::exp(-sec*10)+.08*noise*std::exp(-sec*800));
   if(kind==snare)return value*float((.29*std::sin(tau*(145+50*t.tone)*sec)+.46*noise)*std::exp(-sec*17));
   return value*.23f*high*float(std::exp(-sec*38));
  }
  if(releaseStep>0){level-=releaseStep;if(level<=0){alive=false;return 0;}}
  else level=std::min(1.f,level+float(1/std::max(5.,rate*t.attack)));
  if(kind==sampler){
   if(!t.sample||pos>=t.sample->b.getNumSamples()-1){alive=false;return 0;}
   auto* a=t.sample->b.getReadPointer(0);int i=(int)pos;float x=a[i]+float(pos-i)*(a[i+1]-a[i]);pos+=sampleSpeed;return x*level*value*.65f;
  }
  double a=phase,b=phase2;
  phase+=step;phase-=int(phase);phase2+=drift;phase2-=int(phase2);sub+=step*.5;sub-=int(sub);
  float first=(float)std::sin(tau*a),second=saw(b,drift);
  if(kind==keys){
   first+=.27f*float(std::sin(tau*2*a)*std::exp(-sec*2.3));second=float(std::sin(tau*b*3)*std::exp(-sec*3.7));
  }else if(kind==pad||kind==lead)first=saw(a,step);
  if(kind==pluck)second=float(std::sin(tau*b*2));
  float x=first+(second-first)*t.blend+t.sub*(float)std::sin(tau*sub);
  filter+=cutoff*(x-filter);
  float amp=kind==bass?.42f:kind==lead?.26f:.19f;
  if(kind==keys)amp*=.25f+.75f*float(std::exp(-.92*sec));
  if(kind==pluck)amp*=float(std::exp(-6*sec));
  return filter*value*level*amp;
 }
};
struct Synth {
 std::array<Voice,32> voices{};
 void event(const Track& t,Event e,double rate){
  if(e.vel<=0){for(auto& v:voices)if(v.alive&&v.uid==e.uid&&v.key==e.key)v.off(t.release,rate);return;}
  auto* dst=&voices[0];for(auto& v:voices){if(!v.alive){dst=&v;break;}if(v.age>dst->age)dst=&v;}
  dst->start(t,e,rate);
 }
 void render(const Track& t,Buffer& a,double rate,int start,int end){
  float cutoff=float(1-std::exp(-tau*(120.+t.tone*t.tone*13200)/rate));
  auto* x=a.getWritePointer(0);auto* y=a.getWritePointer(1);
  for(auto& v:voices)if(v.alive)for(int i=start;i<end&&v.alive;++i){auto value=v.tick(t,rate,cutoff);x[i]+=value;y[i]+=value;}
 }
};
inline vector<int> harmony(int root,int key,bool minor,int size,int inversion){
 const int majorScale[]={0,2,4,5,7,9,11},minorScale[]={0,2,3,5,7,8,10};
 auto* scale=minor?minorScale:majorScale;
 int base=root-(root-key+120)%12;int d=0;
 while(d<6&&base+scale[d]<root)++d;
 if(base+scale[d]!=root)return {root};
 vector<int> notes;
 for(int i=0;i<size;++i){int j=d+2*i;int n=base+12*(j/7)+scale[j%7]+(i<inversion?12:0);if(n<128)notes.push_back(n);}
 std::sort(notes.begin(),notes.end());return notes;
}
inline float automationAt(const vector<Point>& points,double at){
 if(points.empty())return 0;
 auto it=std::lower_bound(points.begin(),points.end(),at,[](Point p,double a){return p.at<a;});
 if(it==points.end())return points.back().db;
 if(it==points.begin())return it->db;
 auto& prev=*(it-1);return prev.db+float((at-prev.at)/(it->at-prev.at))*(it->db-prev.db);
}
struct Align {
 Buffer memory;int pos=0,delay=0;
 void setup(int frames){delay=frames;memory.setSize(2,std::max(1,frames));memory.clear();}
 void clear(){memory.clear();pos=0;}
 void run(Buffer& b,int n){
  if(!delay)return;
  for(int i=0;i<n;++i){
   for(int c=0;c<2;++c)std::swap(b.getWritePointer(c)[i],memory.getWritePointer(c)[pos]);
   if(++pos==delay)pos=0;
  }
 }
};
}
