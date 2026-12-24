#pragma once
#include "Plugins.hpp"
#include <complex>
namespace va {
inline const String eqID="VORTEX EQ", dynamicsID="VORTEX Dynamics";
inline bool customFX(const String& id){return id==eqID||id==dynamicsID;}
struct Band {
 float hz=1000,db=0,q=1,bend=2;
 int shape=0,join=0;
 bool bypass=false;
};
struct ZoneFX {
 float low=20,high=20000,gain=0,threshold=-30,depth=8,ratio=4,attack=8,release=130;
 int filter=0;
 bool enabled=true;
};
struct CurveFX {
 std::array<Band,20> bands{};
 std::array<ZoneFX,16> zones{};
 ZoneFX whole{};
 int count=0,sections=0,key=0;
 bool volume=true,spectral=false,rms=false,limit=false;
 float trim=0,ceiling=-1,drive=0;
 static float hzAt(float v){return 20.f*std::exp2(v*9.965784285f);}
 static float axis(float f){return std::log2(std::max(20.f,f)/20.f)/9.965784285f;}
 static float curved(float x,const Band& a){
  if(a.join==1)return x;
  if(a.join==2)return std::pow(x,std::max(.15f,a.bend));
  return 1-std::pow(1-x,std::max(.15f,a.bend));
 }
 float gain(float f)const{
  f=std::max(f,1.f);
  float value=0;
  const Band* left=nullptr;
  const Band* right=nullptr;
  for(int i=0;i<count;++i){
   auto& a=bands[i];if(a.bypass)continue;
   if(a.hz<=f&&(!left||a.hz>left->hz))left=&a;
   if(a.hz>f&&(!right||a.hz<right->hz))right=&a;
   float x=std::log2(f/a.hz),w=x*a.q;
   if(a.shape==0)value+=a.db*std::exp(-.69314718f*w*w);
   if(a.shape==1)value+=a.db/(1+std::exp2(w*5));
   if(a.shape==2)value+=a.db/(1+std::exp2(-w*5));
   if(a.shape==3)value+=std::min(0.f,w*12.f)+a.db;
   if(a.shape==4)value+=std::min(0.f,-w*12.f)+a.db;
  }
  if(left&&right&&left->join){
   auto t=curved(std::clamp(std::log(f/left->hz)/std::log(right->hz/left->hz),0.f,1.f),*left);
   value=std::lerp(left->db,right->db,t);
  }
  return std::clamp(value,-96.f,24.f);
 }
 int region(float hz)const{
  for(int i=sections-1;i>=0;--i)if(hz>=zones[i].low&&hz<=zones[i].high)return i;
  return -1;
 }
 float staticGain(float f)const{
  float v=0;int index=region(f);
  for(int i=0;i<sections;++i){
   auto& z=zones[i];if(!z.enabled)continue;
   if(z.filter==0){if(i==index)v+=z.gain;}
   else if(z.filter==1)v+=std::min(0.f,24*std::log2(std::max(f,1.f)/z.low))+(index==i?z.gain:0.f);
   else if(z.filter==2)v+=std::min(0.f,-24*std::log2(std::max(f,1.f)/z.high))+(index==i?z.gain:0.f);
   else if(z.filter==3)v+=z.gain/(1+std::pow(f/z.high,6.f));
   else if(z.filter==4)v+=z.gain/(1+std::pow(z.low/std::max(1.f,f),6.f));
  }
  return std::clamp(v,-96.f,24.f);
 }
 // Explicit versioned fields, independent of binary layout. Parse only on owner thread.
 String encode()const{
  StringArray a;auto add=[&](auto x){a.add(String(double(x),8));};
  add(1);add(count);add(sections);add(key);add(volume);add(spectral);add(rms);add(limit);add(trim);add(ceiling);add(drive);
  for(int i=0;i<count;++i){auto& p=bands[i];add(p.hz);add(p.db);add(p.q);add(p.bend);add(p.shape);add(p.join);add(p.bypass);}
  for(int i=-1;i<sections;++i){auto& z=i<0?whole:zones[i];add(z.low);add(z.high);add(z.gain);add(z.threshold);add(z.depth);add(z.ratio);add(z.attack);add(z.release);add(z.filter);add(z.enabled);}
  return a.joinIntoString(",");
 }
 static CurveFX decode(String text){
  CurveFX r;if(text.isEmpty())return r;
  require(text.length()<9000&&text.containsOnly("0123456789.,-"),"Invalid VORTEX insert state");
  auto values=StringArray::fromTokens(text,",","");int n=0;
  auto get=[&](float a,float b){
   require(n<values.size(),"Truncated VORTEX insert");
   auto str=values[n++].toStdString();char* end=nullptr;double v=std::strtod(str.c_str(),&end);
   require(!str.empty()&&end==str.c_str()+str.size()&&finite(float(v),a,b),"Invalid VORTEX insert value");return float(v);
  };
  auto integer=[&](int high){auto v=get(0,float(high));require(int(v)==v,"Expected an integer");return int(v);};
  require(integer(1)==1,"Unknown VORTEX insert version");
  r.count=integer(20);r.sections=integer(16);r.key=integer(16000000);
  r.volume=integer(1);r.spectral=integer(1);r.rms=integer(1);r.limit=integer(1);
  r.trim=get(-24,12);r.ceiling=get(-36,0);r.drive=get(-24,36);
  for(int i=0;i<r.count;++i){
   auto& p=r.bands[i];p.hz=get(20,20000);p.db=get(-24,24);p.q=get(.15f,18);p.bend=get(.15f,8);
   p.shape=integer(4);p.join=integer(3);p.bypass=integer(1);
  }
  for(int i=-1;i<r.sections;++i){
   auto& z=i<0?r.whole:r.zones[i];z.low=get(20,20000);z.high=get(20,20000);require(z.low<z.high,"Empty section");
   z.gain=get(-36,18);z.threshold=get(-72,0);z.depth=get(0,48);z.ratio=get(1,32);z.attack=get(.1f,200);z.release=get(5,2000);
   z.filter=integer(4);z.enabled=integer(1);
  }
  require(n==values.size(),"Unexpected insert fields");return r;
 }
};

// Periodic Hann with four-way overlap reconstructs unity at a fixed, reported delay.
// Complex work areas, roots and permutation are allocated when the graph is prepared.
struct SpectrumProcessor final:Processor {
 static constexpr int size=2048,hop=size/4,bins=size/2+1;
 using Complex=std::complex<float>;
 using Wave=std::array<float,size>;
 using Work=std::array<Complex,size>;
 struct Data{
  CurveFX patch;
  std::array<float,bins> gain{};
  std::array<int,bins> zone{};
  std::array<float,17> attack{},release{};
 };
 std::array<Data,3> data;
 std::atomic<int> middle{1};
 int front=0,back=2,pos=0;
 std::array<int,size> perm{};
 Wave win{};
 Work roots{};
 std::array<Wave,4> ring{};
 std::array<Wave,2> out{};
 std::array<Work,4> fft{};
 std::array<float,bins> atten{};
 std::array<std::atomic<float>,bins> meter{},reduction{};
 std::atomic<float> fullReduction{0},maxReduction{0};
 std::atomic<bool> metering{false};
 std::atomic<float> wet{1};
 bool dynamics;
 float sr,wide=0,guard=1;
 String saved;
 explicit SpectrumProcessor(String id,String state,double rate):dynamics(id==dynamicsID),sr(float(rate)),saved(state){
  for(int i=0;i<size;++i){
   win[i]=.5f-.5f*std::cos(float(tau*i/size));
   roots[i]=std::polar(1.f,-float(tau*i/size));
   for(int b=0,k=i;b<11;++b,k>>=1)perm[i]=2*perm[i]+(k&1);
  }
  for(auto& level:meter)level=-96.f;
  publish(CurveFX::decode(state));pull();
 }
 void publish(const CurveFX& x){
  auto& d=data[back];d.patch=x;
  for(int i=0;i<bins;++i){
   float f=sr*i/size;
   d.gain[i]=toGain(dynamics?x.staticGain(f):x.gain(f));
   d.zone[i]=x.region(f)+1;
  }
  for(int i=0;i<=x.sections;++i){
   auto& z=i?x.zones[i-1]:x.whole;
   d.attack[i]=1-std::exp(-hop*1000.f/(sr*z.attack));
   d.release[i]=1-std::exp(-hop*1000.f/(sr*z.release));
  }
  back=middle.exchange(back|4)&3;
 }
 void pull(){if(middle.load()&4)front=middle.exchange(front)&3;}
 int count()const override{return 1;}
 String label(int)const override{return "Wet mix";}
 float read(int)const override{return wet.load();}
 void write(int,float v)override{wet=std::clamp(v,0.f,1.f);}
 String state()const override{return saved;}
 int latency()const override{return size;}
 String title()const override{return dynamics?dynamicsID:eqID;}
 void reset()override{ring={};out={};pos=0;wide=0;guard=1;atten={};rmsEnergy=0;}
 void transform(Work& a,bool inverse){
  for(int i=0;i<size;++i)if(i<perm[i])std::swap(a[i],a[perm[i]]);
  for(int len=2;len<=size;len*=2)for(int start=0;start<size;start+=len)for(int j=0;j<len/2;++j){
   Complex w=roots[j*(size/len)];if(inverse)w=std::conj(w);
   auto even=a[start+j],odd=w*a[start+j+len/2];a[start+j]=even+odd;a[start+j+len/2]=even-odd;
  }
 }
 static float detect(float level,const ZoneFX& z,bool limiting){
  float over=std::max(0.f,level-z.threshold);
  return std::min(z.depth,over*(limiting?1.f:1-1/z.ratio));
 }
 void frame(){
  const auto& d=data[front];auto& p=d.patch;bool keyed=dynamics&&p.spectral,visual=metering.load();
  for(int ch=0;ch<(keyed?4:2);++ch){
   for(int i=0;i<size;++i)fft[ch][i]=ring[ch][(pos+i)%size]*win[i];
   transform(fft[ch],false);
  }
  float maxCut=0;
  for(int k=0;k<bins;++k){
   float cut=0;
   if(keyed||visual){
    auto magnitude=[&](int ch){return std::sqrt(std::max(std::norm(fft[ch][k]),std::norm(fft[ch+1][k])))*(4.f/size);};
    float level=toDb(magnitude(0));
    if(visual)meter[k].store(level,std::memory_order_relaxed);
    if(keyed){
     int i=d.zone[k];auto& z=i?p.zones[i-1]:p.whole;
     auto trigger=toDb(magnitude(2))+p.drive;
     float overlap=std::clamp((level+84)/24,0.f,1.f);
     float target=z.enabled?detect(trigger,z,p.limit)*overlap:0;
     atten[k]+=(target-atten[k])*(target>atten[k]?d.attack[i]:d.release[i]);
     cut=z.enabled?atten[k]:0;maxCut=std::max(maxCut,cut);
    }
    if(visual)reduction[k].store(cut,std::memory_order_relaxed);
   }
   float factor=d.gain[k]*(cut>0?toGain(-cut):1);
   for(int ch=0;ch<2;++ch){
    fft[ch][k]*=factor;
    if(k>0&&k<size/2)fft[ch][size-k]*=factor;
   }
  }
  maxReduction=maxCut;
  for(int ch=0;ch<2;++ch){
   transform(fft[ch],true);
   for(int i=0;i<size;++i)out[ch][(pos+i)%size]+=fft[ch][i].real()*win[i]*(2.f/(3*size));
  }
 }
 float rmsEnergy=0;
 void keyedProcess(Buffer& audio,int n,const Buffer* external){
  pull();auto& p=data[front].patch;const float mix=wet.load(),gain=toGain(p.trim),ceiling=toGain(p.ceiling);
  float a=1-std::exp(-1000.f/(sr*p.whole.attack)),b=1-std::exp(-1000.f/(sr*p.whole.release)),power=1-std::exp(-1/(sr*.025f));
  auto* left=audio.getWritePointer(0);auto* right=audio.getWritePointer(1);
  for(int i=0;i<n;++i){
   float l=left[i],r=right[i];
   float kl=external?external->getSample(0,i):l,kr=external?external->getSample(1,i):r;
   float yl=out[0][pos],yr=out[1][pos],dryL=ring[0][pos],dryR=ring[1][pos];
   float triggerL=ring[2][pos],triggerR=ring[3][pos];
   out[0][pos]=out[1][pos]=0;
   ring[0][pos]=l;ring[1][pos]=r;ring[2][pos]=kl;ring[3][pos]=kr;
   if(dynamics&&p.volume){
    rmsEnergy+=(.5f*(triggerL*triggerL+triggerR*triggerR)-rmsEnergy)*power;
    float level=p.rms?std::sqrt(std::max(0.f,rmsEnergy)):std::max(std::abs(triggerL),std::abs(triggerR));
    float target=detect(toDb(level)+p.drive,p.whole,p.limit);
    wide+=(target-wide)*(target>wide?a:b);
   }else wide=0;
   float scale=gain*(wide>0?toGain(-wide):1);
   float x=std::lerp(dryL,yl*scale,mix),y=std::lerp(dryR,yr*scale,mix);
   if(dynamics&&p.limit&&p.volume&&mix>0){
    float peak=std::max(std::abs(x),std::abs(y));
    guard=std::min(guard+(1-guard)*b,ceiling/std::max(ceiling,peak));
    x*=guard;y*=guard;
   }else guard=1;
   left[i]=x;right[i]=y;
   if(++pos==size)pos=0;
   if(pos%hop==0)frame();
  }
  fullReduction=wide-toDb(guard);
 }
 void process(Buffer& audio,MidiBuffer&,int n,const ClockInfo&)override{keyedProcess(audio,n,nullptr);}
};
}
