#include "slots.hpp"
namespace clean_slots {
extern "C" void settleCells(World* w,Byte drain){
    if(drain){
        if(w->outgoing->age || w->primary->age)drainWindows(w);
        if(w->pendingIO)retireSlots(w);
    }
    if(!cellIdle(w)){
        lockCell(w);
        w->cancel=1;
        cancelRead(w->ticket);
        unlockCell(w);
        if(workerThread())yieldRead();
        else serviceCell(w,1);
        AlternateSlot* pending=w->incomingAlt;
        w->kind=0;
        w->cancel=0;
        pending->reset();
        w->incoming->reset();
    }
    w->kind=0;
    w->row=0;
    w->queued=0;
    clearBits(w->event,0);
}

extern "C" void resetQueue(World* w){
    w->queued=0;
    if(w->incoming->image){
        w->incoming->reset();
        w->staging=w->incoming->image;
    }else w->incomingAlt->reset();
    w->kind=0;
    endStaging(w);
}

extern "C" void lockCell(World* w){waitOne(w->semaphore,1,0);}
extern "C" void unlockCell(World* w){signalOne(w->semaphore,1);}
extern "C" void signalLoaded(World* w){setBits(w->event,2);}
extern "C" void signalPending(World* w){setBits(w->event,1);}

extern "C" void releaseAlternate(World* w){
    AlternateSlot* slot=w->outgoingAlt;
    if(static_cast<volatile AlternateSlot*>(slot)->image && slot->active){
        releaseTable(w,&static_cast<volatile AlternateSlot*>(slot)->image->list);
        w->outgoingAlt->active=0;
        worldMarker(w);
    }
}

extern "C" void retirePrimary(World* w){
    w->swapPrimary();
    retireSlots(w);
    w->outgoing->reset();
    w->swapPrimary();
}

extern "C" void releaseActive(World* w){
    AlternateSlot* slot=w->alternate;
    if(static_cast<volatile AlternateSlot*>(slot)->image && slot->active){
        releaseTable(w,&static_cast<volatile AlternateSlot*>(slot)->image->list);
        w->alternate->active=0;
        worldMarker(w);
    }
}

// A matching row consumes a ring position even for a null list.
extern "C" void releaseTable(World* w,const List* rows){
    if(rows){
        const ShortBinding* b=rows->rows;
        int i=0;
        while(i<rows->count){
            Resource* r=passSecond(w,resource12(w,b->key));
            if(r->code==b->source){
                appendPending(w,r->data);
                r->data=0;
                r->code=0;
            }
            ++b;
            ++i;
        }
    }
    worldMarker(w);
}

// Replacement drops a cached list even if its owner compares equal.
// Preserve the observed source-then-tag store order.
extern "C" void publishTable(World* w,const List* rows,U coordinates){
    const ShortBinding* b=rows->rows;
    for(int i=0;i<rows->count;){
        Resource* r=resource12(w,b->key);
        void* prior=r->data;
        if(prior){
            appendPending(w,prior);
            r->data=0;
        }
        volatile Resource& published=*r;
        published.code=b->source;
        published.other=coordinates|0x80000000u;
        passSecond(w,r);
        ++b;
        ++i;
    }
}
}
