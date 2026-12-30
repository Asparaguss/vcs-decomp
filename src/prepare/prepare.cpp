#include "prepare.hpp"
namespace clean_slots {
inline Request* find(Table* t,int x,int y){
    if(y<0 || y>=36)return 0;
    CellRow* row=t->grid+y;
    int offset=x-row->offset;
    if(offset<0)return 0;
    Request* p=row->first+offset;
    if(p<row[1].first)return p;
    return 0;
}
inline Byte match(const Slot* s,int x,int y){
    return s->x==x && s->y==y;
}
inline Byte matchGroup(const AlternateSlot* s,int x,int y){
    return s->x==x && s->y==y;
}
extern "C" void allocateWorldRegion(World* w){
    if(!w->region){
        w->regionBytes=0x472f70;
        w->region=static_cast<Byte*>(allocateImage(&mainHeap,w->regionBytes));
        w->scratch=w->region+0x3b6000;
        w->groups[0].image=reinterpret_cast<AltTable*>(w->scratch);
        w->event=newEventFlag(streamEventName,0x200,0,0);
        w->semaphore=newSemaphore(&streamSemaphoreName,0,1,1,0);
        if(!static_cast<clean_world_owner::Heap&>(sceneHeap).active)activateSceneHeap(static_cast<clean_world_owner::Heap*>(&sceneHeap),0);
    }
}
extern "C" void updateSceneArea(World* w,const ScenePosition* p){
    unsigned old=w->area;
    int area=collisionArea;
    if(old!=area)streamArea(w,area,0);
    // Rows are staggered by half a cell. Casting to int truncates toward zero.
    int y=int((p->y-(-2000.f))*(1.f/108.25f));
    int x=int((p->x-(-2400.f))*(1.f/125.f)+(y&1)*0.5f);
    Rule* selected=w->selected;
    if(selected){
        x=selected->first;
        y=selected->second;
    }
    int gy=y/3;
    int gx=x/3;
    if(!find(w->table,x,y))return;
    Slot* outgoing=w->outgoing;
    if(match(outgoing,x,y) && outgoing->ready && groupReady(w,gx,gy))promoteSector(w);
    retireSlots(w);
    Slot* primary=w->primary;
    if(match(primary,x,y) && primary->ready)return;
    if(!cellIdle(w)){
        if(Byte(static_cast<volatile AlternateSlot*>(w->incomingAlt)->image!=0)){
            if(!matchGroup(w->incomingAlt,gx,gy))settleCells(w,0);
        }else{
            Slot* incoming=w->incoming;
            if(!match(incoming,x,y) || !incoming->ready)settleCells(w,0);
        }
        if(!cellIdle(w))serviceCell(w,1);
    }
    // A held request drains synchronously before the cell is promoted.
    while(!cellReady(w,x,y)){
        while(!requestCell(w,x,y))drainWindows(w);
        if(!cellIdle(w))serviceCell(w,1);
    }
    Slot* incoming=w->incoming;
    if(match(incoming,x,y)){
        Slot* old=w->outgoing;
        w->outgoing=incoming;
        w->incoming=old;
    }
    promoteSector(w);
}
}
