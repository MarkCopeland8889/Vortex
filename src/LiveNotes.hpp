#pragma once
// Compiled by the editor. Only the audio thread touches playback counters.
struct PlayMap {
 struct Chord {std::array<int,16> notes{};int count=0,style=0;};
 std::array<vector<Chord>,128> shapes;
 Generator settings;
};
struct TriggerId {
 uint64_t low=0,high=0;
 void add(int k){(k<64?low:high)|=uint64_t(1)<<(k&63);}
 bool operator==(const TriggerId&)const=default;
};
struct StepPosition {
 TriggerId id;
 int chord=0,arp=0,stroke=0,line=0;
};
struct ActiveTone {int id=0,key=0,sound=0;};
struct Run {
 int dest=0,source=0,group=0,mode=0,count=0,slot=0,tab=0,line=0,step=0,index=0,pass=0,orderCount=0;
 bool manual=false,starting=true,down=true,legacy=false,synced=false,finished=false;
 double due=0,gateOff=-1;
 std::array<int,128> notes{};
 std::array<bool,128> pressed{};
 std::array<float,128> levels{};
 std::array<ActiveTone,16> tones{};
 std::array<uint16_t,128*3*2> sequence{};
};
