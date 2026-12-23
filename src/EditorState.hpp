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
