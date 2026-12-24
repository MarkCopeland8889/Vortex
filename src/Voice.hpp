#pragma once
#include "Document.hpp"
namespace va {
struct Event {Frame time=0;int key=0;float vel=0;int uid=0;Frame until=0;int gesture=0;Articulation expression{};};
struct Voice {
 int key=0,uid=0,kind=0;Frame offset=0;
 double phase=0,phase2=0,sub=0,pos=0,step=0,drift=0,sampleSpeed=0;
 float level=0,value=0,filter=0,prev=0,releaseStep=0;
 float integrator1=0,integrator2=0;double cyclesPerSec=.5;
 int age=0;uint32 seed=0;bool alive=false;int drum=-1;
 int playMode=0;float decayPad=0,padGain=1,low[2]{},high[2]{};
 void start(const Track& t,const Event& e,double rate){
  *this={};offset=e.time;key=e.key;uid=e.uid;alive=true;kind=t.sound;value=e.vel;
  if(kind==kit){
   drum=key-36;if(!t.padActive(drum)){alive=false;return;}
   auto& cfg=t.padState[drum];playMode=cfg.mode;decayPad=cfg.envelope?0.f:cfg.release;
   kind=t.pads[drum]?sampler:drum==0?kick:(drum==2||drum==4)?snare:hats;
  }
  seed=1+(uint32)key*331;step=std::min(.46,MidiMessage::getMidiNoteInHertz(key)/rate);
  drift=std::min(.47,step*std::pow(2.,(t.detune+t.interval)/12.));
  if(drum>=0&&t.pads[drum])sampleSpeed=t.pads[drum]->rate/rate*std::exp2((t.padState[drum].pitch+t.padState[drum].fine/100.)/12.);
  else if(t.sample)sampleSpeed=t.sample->rate/rate*std::pow(2.,(key-t.root)/12.);
 }
 void off(float amount,double rate){
  if(drum>=0){
   if(!playMode)return;
   if(decayPad==0)alive=false;else releaseStep=float(1/(decayPad*rate));return;
  }
  if(kind>=kick&&kind<=hats)return;
  releaseStep=std::max(.0000001f,float(level/std::max(2.,amount*rate)));
 }
 // A pad owns a stereo voice. The bounce and the live instrument share this path.
 void renderPad(const Track& t,double rate,float& left,float& right){
  if(!t.padActive(drum)){alive=false;return;}
  const auto& p=t.padState[drum];const auto& sample=t.pads[drum];
  if(!sample){alive=false;return;}
  int total=sample->b.getNumSamples(),a=std::clamp(int(total*p.lo),0,total-1),z=std::clamp(int(std::round(total*p.hi)),a+1,total);
  if(pos>=z-a){
   if(playMode!=1){alive=false;return;}
   pos=std::fmod(pos,double(z-a));
  }
  double u=pos/(z-a),read=std::clamp(p.reverse?z-1-pos:a+pos,double(a),double(z-1));
  int i=int(read),j=std::min(z-1,i+1);
  float vol=p.envelope?p.curves[0].at(u,.5f)*2:1;
  float pan=std::clamp(p.pan+(p.envelope?2*p.curves[3].at(u,.5f)-1:0),-1.f,1.f);
  auto coeff=[&](int n){return float(1-std::exp(-tau*std::min(rate*.46,20.*std::pow(1000.,p.curves[n].at(u)))/rate));};
  float l=p.envelope&&!p.curves[1].points.empty()?coeff(1):0.f;
  float h=p.envelope&&!p.curves[2].points.empty()?coeff(2):0.f;
  if(!p.envelope&&p.attack>0)vol*=float(std::min(1.,age/(rate*p.attack)));
  if(!p.envelope&&p.release>0&&playMode!=1)vol*=float(std::min(1.,(z-a-pos)/(sampleSpeed*rate*p.release)));
  vol*=toGain(p.volume)*value*padGain;
  for(int ch=0;ch<2;++ch){
   auto* v=sample->b.getReadPointer(ch);float q=v[i]+float(read-i)*(v[j]-v[i]);
   if(l>0){low[ch]+=l*(q-low[ch]);q=low[ch];}
   if(h>0){high[ch]+=h*(q-high[ch]);q-=high[ch];}
   if(ch)right+=q*vol*std::min(1.f,1+pan);else left+=q*vol*std::min(1.f,1-pan);
  }
  pos+=sampleSpeed;++age;
  if((releaseStep>0&&(padGain-=releaseStep)<=0)||(playMode!=1&&pos>=z-a))alive=false;
 }
 static float saw(double x,double dt){
  double y=x*2-1;
  if(x<dt){double f=x/dt;y+=(1-f)*(1-f);}
  if(x>1-dt){double f=(x-1)/dt;y-=(1+f)*(1+f);}
  return float(y);
 }
 static float shape(int wave,double phase,double dt,float width,float fallback){
  if(!wave)return fallback;
  if(wave==1)return (float)std::sin(tau*phase);
  if(wave==2)return (float)(1.-4.*std::abs(phase-.5));
  if(wave==3)return saw(phase,dt);
  double shifted=phase+(wave==4?.5:width);shifted-=int(shifted);
  return saw(phase,dt)-saw(shifted,dt);
 }
 float tick(const Track& t,double rate,float cutoff){
  if(!alive)return 0;
  double sec=age++/rate;
  seed=seed*1664525u+1013904223u;
  float noise=(float)(int32)seed/2147483648.f;
  if(kind>=kick&&kind<=hats){
   if(sec>(drum==13||drum==15?2.:.85)){alive=false;return 0;}
   auto high=noise-prev;prev=noise;
   if(drum>0&&drum!=2&&drum!=6){
    auto dec=[&](double f){return float(std::exp(-sec*f));};
    auto sin=[&](double f){return float(std::sin(tau*sec*f));};
    if(drum==1||drum==12)return value*(.42f*sin(drum==1?845:1430)+.21f*sin(drum==1?1460:1900)+.14f*noise)*dec(drum==1?100:64);
    if(drum==3){double local=sec<.041?std::fmod(sec,.0135):sec-.04;return value*(.27f*high+.13f*noise)*float(std::exp(-(sec<.041?142:19)*local));}
    if(drum==4)return value*(.36f*noise+.32f*sin(219)) *dec(13);
    if(drum==5||drum==7||drum==9||drum==11){
     double f=drum==11?259:drum==5?88:drum==7?123:178;
     return value*(.57f*float(std::sin(tau*(sec*f+.62*(1-std::exp(-sec*54)))))+.1f*sin(f*1.55))*dec(drum==11?13:9)+.05f*noise*dec(90);
    }
    if(drum==8||drum==10||drum==14)return value*.18f*high*dec(drum==8?57:drum==10?10:24);
    return value*(.13f*high+.07f*sin(3477)*sin(5432)+.05f*sin(2240))*dec(drum==13?3:6);
   }
   if(kind==kick)return value*float(.83*std::sin(tau*((42+16*t.tone)*sec+2.12*(1-std::exp(-sec*52))))*std::exp(-sec*10)+.08*noise*std::exp(-sec*800));
   if(kind==snare)return value*float((.29*std::sin(tau*(145+50*t.tone)*sec)+.46*noise)*std::exp(-sec*17));
   return value*.23f*high*float(std::exp(-sec*38));
  }
  if(releaseStep>0){level-=releaseStep;if(level<=0){alive=false;return 0;}}
  else if(sec>t.attack)level=t.sustain+(1-t.sustain)*float(std::exp(-4*(sec-t.attack)/std::max(.001f,t.decay)));
  else level=std::min(1.f,level+float(1/std::max(5.,rate*t.attack)));
  if(kind==sampler){
   const auto& source=drum>=0?t.pads[drum]:t.sample;
   if(!source||pos>=source->b.getNumSamples()-1){alive=false;return 0;}
   auto* a=source->b.getReadPointer(0);int i=(int)pos;float x=a[i]+float(pos-i)*(a[i+1]-a[i]);pos+=sampleSpeed;return x*level*value*.65f;
  }
  double a=phase,b=phase2;
  phase+=step;phase-=int(phase);phase2+=drift;phase2-=int(phase2);sub+=step*.5;sub-=int(sub);
  float first=(float)std::sin(tau*a),second=saw(b,drift);
  if(kind==keys){
   first+=.27f*float(std::sin(tau*2*a)*std::exp(-sec*2.3));second=float(std::sin(tau*b*3)*std::exp(-sec*3.7));
  }else if(kind==pad||kind==lead)first=saw(a,step);
  if(kind==pluck)second=float(std::sin(tau*b*2));
  first=shape(t.oscA,a,step,t.width,first);second=shape(t.oscB,b,drift,t.width,second);
  float x=first+(second-first)*t.blend+t.sub*(float)std::sin(tau*sub)+noise*t.noise;
  if(t.drive>0)x=std::tanh(x*(1+5*t.drive));
  if(t.oscA||t.oscB||t.mode||t.env||t.resonance||t.wobble){
   float m=t.tone+t.env*float(std::exp(-4*sec/std::max(.005f,t.decay)))+t.wobble*(float)std::sin(tau*sec*cyclesPerSec);
   m=std::clamp(m,0.f,1.f);
   auto hz=std::min(.42*rate,55.+m*m*14500*(.65+.35*value));
   float g=(float)std::tan(std::numbers::pi*hz/rate),k=1.95f-1.82f*t.resonance;
   const float bp=(integrator1+g*(x-integrator2))/(1+g*(g+k)),lp=integrator2+g*bp;
   integrator1=2*bp-integrator1;integrator2=2*lp-integrator2;
   filter=t.mode==2?x-k*bp-lp:t.mode==1?bp:lp;
  }else filter+=cutoff*(x-filter);
  float amp=kind==bass?.42f:kind==lead?.26f:.19f;
  if(kind==keys)amp*=.25f+.75f*float(std::exp(-.92*sec));
  if(kind==pluck)amp*=float(std::exp(-6*sec));
  return filter*value*level*amp;
 }
};
struct Synth {
 std::array<Voice,32> voices{};double bpm=120;
 void event(const Track& t,Event e,double rate){
  if(e.vel<=0){for(auto& v:voices)if(v.alive&&v.uid==e.uid&&v.key==e.key)v.off(t.release,rate);return;}
  if(t.sound==kit&&(e.key==42||e.key==44))for(auto& v:voices)if(v.alive&&v.key==46)v.alive=false;
  auto* dst=&voices[0];for(auto& v:voices){if(!v.alive){dst=&v;break;}if(v.age>dst->age)dst=&v;}
  dst->start(t,e,rate);dst->cyclesPerSec=bpm/240.;
 }
 void render(const Track& t,Buffer& a,double rate,int start,int end){
  float cutoff=float(1-std::exp(-tau*(120.+t.tone*t.tone*13200)/rate));
  auto* x=a.getWritePointer(0);auto* y=a.getWritePointer(1);
  for(auto& v:voices)if(v.alive){
   if(v.kind<=lead)v.drift=std::min(.47,v.step*std::pow(2.,(t.detune+t.interval)/12.));
   if(v.kind==sampler&&v.drum<0&&t.sample)v.sampleSpeed=t.sample->rate/rate*std::pow(2.,(v.key-t.root)/12.);
   for(int i=start;i<end&&v.alive;++i){if(v.drum>=0&&v.kind==sampler){v.renderPad(t,rate,x[i],y[i]);continue;}auto value=v.tick(t,rate,cutoff);x[i]+=value;y[i]+=value;}
  }
 }
};
inline vector<int> harmony(int root,int key,bool minor,int size,int inversion,bool rotate=true,bool doubleRoot=false){
 const int majorScale[]={0,2,4,5,7,9,11},minorScale[]={0,2,3,5,7,8,10};
 auto* scale=minor?minorScale:majorScale;
 int base=root-(root-key+120)%12;int d=0;
 while(d<6&&base+scale[d]<root)++d;
 // Chromatic roots borrow the adjacent lower degree's intervals. Never
 // substitute a scale degree for the key that actually started the chord.
 if(base+scale[d]!=root){if(base+scale[d]>root&&d>0)--d;base=root-scale[d];}
 vector<int> notes;
 for(int i=0;i<size;++i){
  if(doubleRoot&&i==3){notes.push_back(root+12);continue;}
  int j=d+2*(i-((doubleRoot&&i>3)?1:0));notes.push_back(base+12*(j/7)+scale[j%7]);
 }
 // The inserted octave sits above the seventh in cumulative voicings.
 if(doubleRoot&&size>4)std::sort(notes.begin(),notes.end());
 // Each rightward step either raises the lowest voice, or opens the upper voices above a held bass.
 if(rotate){
  for(int k=0;k<inversion&&notes.size()>1;++k){
   int lowest=notes.front();auto next=lowest+12;notes.erase(notes.begin());
   while(std::find(notes.begin(),notes.end(),next)!=notes.end())next+=12;
   if(next>127){notes.insert(notes.begin(),lowest);break;}
   notes.insert(std::lower_bound(notes.begin(),notes.end(),next),next);
  }
 }else if(size>1){
  for(int k=0;k<inversion;++k){
   int i=size-1-k%(size-1),up=notes[i]+12;
   while(std::find(notes.begin(),notes.end(),up)!=notes.end())up+=12;
   if(up<128)notes[i]=up;
  }
 }
 std::erase_if(notes,[](int k){return k<0||k>127;});std::sort(notes.begin(),notes.end());
 notes.erase(std::unique(notes.begin(),notes.end()),notes.end());return notes.empty()?vector<int>{root}:notes;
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
