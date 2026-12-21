#pragma once
namespace va {
inline void Studio::trackDrag(int id,int index,bool grouped){
 if(recordRequest)return;
 gesture=reorderTracks;dragShape=MouseCursor::DraggingHandCursor;
 vector<int> picked,rest;
 for(int i=0;i<int(song.tracks.size());++i)
  (trackSelection.count(song.tracks[i].id)?picked:rest).push_back(i);
 int anchor=int(std::find(picked.begin(),picked.end(),index)-picked.begin());
 drag=[=,this](int,int,bool end){
  if(!moved){if(end&&grouped)select(id);return;}
  // Hit-test against the original row heights, independent of preview order.
  int y=131-scrollY+masterH+(automation?automationH:0);
  int row=0;
  for(int i=0;i<int(song.tracks.size());++i){
   if(mouse.y<y)break;
   row=i;y+=rowH(song.tracks[i].id)+(automation?automationH:0);
  }
  int dest=std::clamp(row-anchor,0,int(rest.size()));
  if(mouse.y<=131)dest=0;
  if(mouse.y>=std::min(rowTop(int(song.tracks.size())),rowsBottom)-1)dest=int(rest.size());
  visualOrder=rest;visualOrder.insert(visualOrder.begin()+dest,picked.begin(),picked.end());
  if(!end){say("Track position "+String(dest+1));return;}
  if(std::is_sorted(visualOrder.begin(),visualOrder.end()))return;
  // Routing and the live mixer are ID-based. Moving headers needs no DSP work.
  doc.edit("Reordered tracks",[&](Song& s){
   auto original=std::move(s.tracks);s.tracks.clear();s.tracks.reserve(original.size());
   for(int i:visualOrder)s.tracks.push_back(std::move(original[i]));
  });
  visualOrder.clear();autosaveCountdown=35;reconcile();say("Reordered tracks");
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
