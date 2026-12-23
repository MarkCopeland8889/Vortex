// State shared between arrangement lanes and the sampler.
struct CurveRef {
 int track=-1,slot=-1,channel=0;String target,name;
 bool operator==(const CurveRef&)const=default;
 Envelope& get(Song& s)const{
  if(slot>=0)return s.track(track)->padState[slot].curves[channel];
  return automations(s,track).get(target,name);
 }
};
CurveRef activeCurve;
std::set<double> pickedPoints;
vector<Point> copyPoints;
std::optional<Envelope> curvePreview;
double curveAt=0;bool curveBox=false,curveTouched=false;
void curveField(Graphics&,Box,RGB,CurveRef,Envelope,float,double,double);
void pointAction(int);
void forgetCurve(){curveBox=false;curvePreview.reset();activeCurve={};pickedPoints.clear();}
File presetRoot;
std::array<unique_ptr<DocumentWindow>,4> generators;
int passView[4]{},lineView=0,editKey=60,baseOct=3,lastVoice=1,lastA=8,lastS=32;
bool wasAdvanced=false;
void savePreset(int,String={});
void recall(const Song&);
void presets(int);
void resetTimes();
void toggleGenerator(int);
void speedBar(Graphics&,Box,int,bool);
void performanceRow(Graphics&,Box);
void popGenerator(int);
void drawGenerator(Graphics&,Box,int);
Variation& editVariation();

struct PadCopy {shared_ptr<Audio> audio;String name;PadSettings config;};
std::optional<PadCopy> padCopy;
std::array<Box,36> padRects;
int padChannel=0,dragIntoPad=0,dragIntoGroup=0;
std::optional<PadSettings> padPreview;
int slotAt(int x,int y){for(int i=0;i<36;++i)if(padRects[i].contains(x,y))return i;return -1;}
void padCommand(int);
void assignPad(int,int,PadCopy);
void placePad(int,int,int,double,bool);
void clipToPad(int,int,const Region&);
void droppedPad(File,int);
void changeGrid(int);
void loadKit(bool);

int folderHover=0,dropLine=-1;
void groupPanel(Graphics&,Box,int);
String trackNumber(int);
static void regroup(Song&,const std::set<int>&,int,int);
bool choosingCycle=false;
double cycleStart=0,cycleFinish=0,scrollFraction=0;
double maxLeft()const{return std::max(0.,song.length()-(edgeX-split)/std::max(px,.1));}
