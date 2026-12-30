#include "slots.hpp"
namespace clean_slots {
extern "C" int setOption(World* w,U key,U value){
    worldMarker(w);
    if(w->options[key]!=value){
        w->options[key]=value;
        w->incoming->ready=0;
        w->outgoing->ready=0;
        w->primary->ready=0;
        chooseAlternative(w,key);
        worldMarker(w);
        return 1;
    }
    return 0;
}

extern "C" bool reloadCell(World* w){
    worldMarker(w);
    if(w->pendingIO)return false;
    settleCells(w,1);
    w->reload=true;
    requestCell(w,w->primary->x,w->primary->y);
    worldMarker(w);
    return true;
}

extern "C" bool cellIdle(World* w){
    U flags;
    int status=pollBits(w->event,4,1,&flags);
    return status!=0 && w->ticket==0;
}

extern "C" void drainWindows(World* w){
    syncImages();
    for(int i=0;i<3;i++){
        ageSlots(w);
        flushWindow(w);
    }
}

// The guest compares the insertion position even at the end of the range.
// A readable final row is part of the caller's data contract.
extern "C" Subcell* lookupSubcell(World* w,int id,int variant){
    int n=w->table->subcells;
    Subcell* first=w->table->subs;
    while(n>0){
        int half=n/2;
        Subcell* p=first+half;
        if((p->id==id && p->variant<variant) || p->id<id){
            first=p+1;
            n-=half+1;
        }else n=half;
    }
    return (first->id==id && first->variant==variant)?first:0;
}

extern "C" void* resetStaging(World* w){
    settleCells(w,1);
    w->incoming->reset();
    w->incomingAlt->reset();
    void* current=w->incoming->image;
    if(current)return current;
    return w->incomingAlt->image;
}

extern "C" void* resetWorld(World* w){
    settleCells(w,1);
    w->primary->x=-1;
    w->alternate->x=-1;
    w->outgoing->x=-1;
    w->outgoingAlt->x=-1;
    w->incoming->x=-1;
    w->incomingAlt->x=-1;
    if(w->table){
        retirePrimary(w);
        retireSlots(w);
        releaseActive(w);
    }
    return w->scratch;
}

extern "C" void unloadScene(World* w){
    retireSlots(w);
    drainWindows(w);
    for(int i=0;i<w->table->count;++i){
        void* data=w->table->rows[i].data;
        if(data)releaseImage(&sceneHeap,data);
        w->table->rows[i].data=0;
    }
}

// The caller ensures room and a power-of-two capacity.
extern "C" void appendPending(World* w,void* payload){
    w->entries[w->pending]=payload;
    w->pending=(w->pending+1)&(w->capacity-1);
}

extern "C" void chooseAlternative(World* w,U key){
    if(!w->table)return;
    w->selected=0;
    for(Rule* p=w->table->rules;p!=w->table->rules+w->table->alternatives;++p){
        if(w->options[p->selector]==p->value && (!w->selected || p->selector==key)){
            if(w->selected)w->options[w->selected->selector]=0;
            w->selected=p;
        }
    }
}
}
