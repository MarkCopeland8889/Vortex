#pragma once
namespace va {
inline String Studio::trackNumber(int id){
 String out;
 for(int depth=0;id&&depth<9;++depth){
  int n=0,parent=song.track(id)->parent;
  for(int i=0;i<int(song.tracks.size());++i){
   auto& t=song.tracks[visualIndex(i)];if(t.parent==parent)++n;if(t.id==id)break;
  }
  out=String(n)+(out.isEmpty()?String{}:"."+out);id=parent;
 }
 return out;
}
inline void Studio::groupPanel(Graphics& g,Box b,int id){
 auto* group=song.track(id);if(!group)return;
 auto area=b.reduced(18,14);box(g,area,folderHover==id?mint.withAlpha(.16f):deck,8);stroke(g,area,folderHover==id?mint:edge,8,2);
 center(g,area.withSizeKeepingCentre(area.getWidth(),36).translated(0,-23),trackNumber(id)+"    "+group->name,20,white,true);
 center(g,area.withSizeKeepingCentre(area.getWidth(),28).translated(0,11),"Drop tracks here to add them to this group",15,mint,true);
 StringArray names;for(auto& t:song.tracks)if(t.parent==id)names.add(trackNumber(t.id)+"  "+t.name);
 center(g,area.reduced(20,0).withHeight(25).withY(area.getCentreY()+36),names.joinIntoString("     /     "),13,quiet);
}
inline void Studio::regroup(Song& s,const std::set<int>& roots,int parent,int position){
 require(!parent||(s.track(parent)&&s.track(parent)->sound==group),"Choose a group");
 auto& tracks=s.tracks;
 for(int id:roots){
  require(s.track(id)!=nullptr,"Invalid source");
  for(int p=parent;p;p=s.track(p)->parent)require(p!=id,"Cannot put a group inside itself");
 }
 for(auto& t:tracks)if(roots.count(t.id))t.parent=parent;
 std::map<int,Order> lists;
 for(auto& t:tracks)if(!roots.count(t.id))lists[t.parent].push_back(t.id);
 auto& list=lists[parent];auto pos=std::clamp(position,0,int(list.size()));
 for(auto& t:tracks)if(roots.count(t.id))list.insert(list.begin()+pos++,t.id);
 Order ids;
 auto visit=[&](auto& self,int p)->void{for(int id:lists[p]){ids.push_back(id);self(self,id);}};
 visit(visit,0);require(ids.size()==tracks.size(),"Invalid group routing");
 vector<Track> out;out.reserve(tracks.size());
 std::map<int,int> indices;for(int i=0;i<int(tracks.size());++i)indices[tracks[i].id]=i;
 for(int id:ids)out.push_back(std::move(tracks[indices[id]]));
 tracks=std::move(out);
}
inline void Studio::trackDrag(int id,int index,bool grouped){
 if(recordRequest)return;
 gesture=reorderTracks;dragShape=MouseCursor::DraggingHandCursor;
 std::set<int> roots=trackSelection;roots.insert(id);
 for(auto& t:song.tracks)for(int p=t.parent;p;p=song.track(p)->parent)if(trackSelection.count(p)){roots.erase(t.id);break;}
 auto moving=[this,roots](int id){for(int p=id;p;p=song.track(p)->parent)if(roots.count(p))return true;return false;};
 drag=[=,this](int,int,bool end){
  if(!moved){if(end&&grouped)select(id);return;}
  visualOrder.clear();dropLine=-1;folderHover=0;
  int y=131-scrollY+masterH+(automation?automationH:0);
  if(mouse.y>=131&&mouse.y<y)return;
  int parent=0,position=0,cut=0;
  int total=int(song.tracks.size());
  if(dragIntoGroup&&mouse.y>=rowsBottom+38&&mouse.x<edgeX){folderHover=dragIntoGroup;cut=total;}
  else if(mouse.y<=131){cut=0;dropLine=y;}
  else if(mouse.y>=std::min(rowTop(total),rowsBottom)-1){cut=total;dropLine=std::min(rowTop(total),rowsBottom)-2;}
  else{
   int row=0;while(row+1<total&&rowTop(row+1)<=mouse.y)++row;
   auto& over=song.tracks[row];int top=rowTop(row),h=rowH(over.id);
   int dy=mouse.y-top;
   if(over.sound==group&&dy>=9&&dy<h-9){folderHover=over.id;cut=total;}
   else{
    parent=over.parent;cut=row+(dy>=h/2?1:0);
    if(over.sound==group&&dy>=h-9)parent=over.id;
    dropLine=rowTop(cut);
   }
  }
  if(folderHover)parent=folderHover;
  if(parent&&moving(parent)){if(end)say("Cannot put a group inside itself");folderHover=0;return;}
  bool routing=false;
  for(int root:roots)if(song.track(root)->parent!=parent)routing=true;
  for(int i=0;i<cut;++i)if(song.tracks[i].parent==parent&&!moving(song.tracks[i].id))++position;
  if(!end){
   if(folderHover){say("Add to "+song.track(parent)->name);return;}
   Order picked;int insert=0;
   for(int i=0;i<total;++i){
    if(moving(song.tracks[i].id))picked.push_back(i);
    else {if(i<cut)++insert;visualOrder.push_back(i);}
   }
   visualOrder.insert(visualOrder.begin()+insert,picked.begin(),picked.end());
   return;
  }
  auto change=[&](Song& s){regroup(s,roots,parent,position);};
  if(routing)edit("Moved tracks to "+(parent?song.track(parent)->name:String("Master")),change);
  else{doc.edit("Reordered tracks",change);autosaveCountdown=35;reconcile();say("Reordered tracks");}
  if(dragIntoGroup)select(dragIntoGroup);
 };
}
inline void Studio::regionDrag(int id,int cid,Gesture kind){
 if(recordRequest)return;
 if(!regions.count(cid))return;
 gesture=kind;
 int index=song.index(id);
 auto& anchor=*song.track(id)->clip(cid);
 double grabbed=xBeat(downAt.x),start=anchor.at,endBeat=anchor.end();
 std::set<int> sources;
 double earliest=start,latest=start;
 if(kind==moveClips)for(auto& t:song.tracks)for(auto& c:t.clips)if(regions.count(c.id)){
  sources.insert(t.id);earliest=std::min(earliest,c.at);latest=std::max(latest,c.at);
 }
 if(kind!=moveClips)sources.insert(id);
 drag=[=,this,lastDelta=1.e15,lastRow=-999](int,int,bool end)mutable{
  if(!moved||!region())return;
  if(dragIntoPad&&mouse.y>=rowsBottom){
   int slot=slotAt(mouse.x,mouse.y);
   if(end&&slot>=0){int dest=dragIntoPad;auto c=*region();endPreview();clipToPad(dest,slot,c);select(dest);dock=instrument;padIndex=slot;}
   return;
  }
  int dest=index;
  if(kind==moveClips){
   dest=0;
   while(dest+1<int(song.tracks.size())&&rowTop(dest+1)<=mouse.y)++dest;
   auto compatible=[&](int offset){
    for(int source:sources){
     int i=song.index(source),k=i+offset;
     if(k<0||k>=int(song.tracks.size())||song.tracks[k].sound==group||song.tracks[k].midi()!=song.tracks[i].midi())return false;
    }
    return true;
   };
   while(dest!=index&&!compatible(dest-index))dest+=dest<index?1:-1;
  }
  double raw=xBeat(mouse.x)-grabbed;
  double origin=kind==trimClip?endBeat:start;
  double target=snap(origin+raw);
  if(kind==moveClips){
   // Snap to a nearby clip boundary when closer than the grid.
   if(layoutSnap){
    double best=std::min(6./px,std::abs(target-(origin+raw)));
    for(auto& other:song.tracks[dest].clips)if(!regions.count(other.id)){
     double adjacent=other.at-region()->len;
     if(region()->audio){
      auto t=song.timeAt(other.at)-song.duration(*region());
      adjacent=song.atTime(t).beatAt(t);
     }
     for(double candidate:{other.end(),adjacent}){
      double d=std::abs(candidate-(origin+raw));if(d<best){best=d;target=candidate;}
     }
    }
   }
   target=start+std::clamp(target-start,-earliest,100000.-latest);
  }else if(kind==trimClip){
   target=std::clamp(target,start+.015625,start+100000.);
   if(auto& c=*region();c.audio){
    auto available=c.reverse?song.duration(c)+c.offset:c.audio->seconds()-c.offset;
    target=std::min(target,start+song.audioBeats(start,available));
   }
  }else{
   double low=0;
   if(auto& c=*region();c.audio){
    auto available=c.reverse?c.audio->seconds()-c.offset-song.duration(c):c.offset;
    auto t=std::max(0.,song.timeAt(start)-std::max(0.,available));
    low=std::min(start,song.atTime(t).beatAt(t));
   }
   target=std::clamp(target,low,std::max(low,endBeat-.015625));
  }
  double delta=target-origin;
  if(lastDelta!=delta||lastRow!=dest){
   lastDelta=delta;lastRow=dest;
   std::map<int,Track> next;
   auto include=[&](int tid){if(!next.contains(tid))next.emplace(tid,*song.track(tid));};
   for(int source:sources){include(source);include(song.tracks[song.index(source)+dest-index].id);}
   if(kind==moveClips){
    for(int source:sources)std::erase_if(next.at(source).clips,[&](auto& c){return regions.count(c.id)>0;});
    for(int source:sources){
     auto& to=next.at(song.tracks[song.index(source)+dest-index].id);
     for(auto& item:song.track(source)->clips)if(regions.count(item.id)){
      auto& c=to.clips.emplace_back(item);
      c.at=std::max(0.,item.at+delta);
      if(c.audio)c.len=song.audioBeats(c.at,song.duration(item));
     }
    }
   }else{
    auto& c=*next.at(id).clip(cid);
    if(kind==trimStart){
     if(c.audio&&!c.reverse)c.offset=std::max(0.,c.offset+song.timeAt(target)-song.timeAt(start));
     c.at=target;c.len=endBeat-target;
     for(auto& n:c.notes)n.at-=delta;
    }else{
     if(c.audio&&c.reverse)c.offset=std::max(0.,c.offset+song.timeAt(endBeat)-song.timeAt(target));
     c.len=target-start;
    }
   }
   auto& graph=*engine.newest;
   if(engine.running||starting)for(auto& [tid,t]:clipDraft)if(!next.contains(tid))graph.strip(tid)->preview(song,song.track(tid),graph.rate);
   clipDraft=std::move(next);
   if(engine.running||starting)for(auto& [tid,t]:clipDraft)graph.strip(tid)->preview(song,&t,graph.rate);
   say((kind==trimClip?String("End   "):String("Start   "))+number(target,3)+" beats   /   "+song.tracks[dest].name);
  }
  if(!end||(!delta&&dest==index))return;
  std::set<int> affected;for(auto& [tid,t]:clipDraft)affected.insert(tid);
  int targetId=song.tracks[dest].id;
  timingEdit(kind==moveClips?"Moved regions":"Trimmed region",[&](Song& s){
   for(auto& [tid,t]:clipDraft){
    auto& dst=*s.track(tid);dst.clips=t.clips;
    for(auto& c:dst.clips)if(regions.count(c.id))s.loopB=std::max(s.loopB,c.end());
   }
  },affected);
  if(targetId!=selected){releaseKeys();armed=false;tap=0;fxIndex=0;}
  selected=targetId;focused=cid;engine.selected=selected;trackSelection.clear();
  for(auto& t:song.tracks)for(auto& c:t.clips)if(regions.count(c.id))trackSelection.insert(t.id);
 };
}
}
