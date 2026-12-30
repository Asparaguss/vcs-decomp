#include "complete.hpp"
namespace clean_slots {
inline Pair::Pair(Request* record,void* data):desc(*record),value(data){
    openRecord(this,record,data);
}
extern "C" void readComplete(World* w,U ticket){
    int received=-1;
    readResult(ticket,&received);
    if(w->ticket!=ticket || cellIdle(w))return;
    w->ticket=0;
    int expected=w->bytes;
    U kind=w->kind;
    // The tex payload excludes the request header.
    if(kind==1 && static_cast<const volatile Request*>(w->row)->kind==0x746578)
        expected-=sizeof(Request);
    if(received<expected){
        signalLoaded(w);
        return;
    }
    if(kind==1){
        IncomingSlot* slot=static_cast<IncomingSlot*>(w->incoming);
        int count=slot->count;
        if(!count)return;
        Request* record=w->row;
        Image* image=slot->records[count-1];
        Pair pair(record,image);
        if(!pair.okay()){
            signalLoaded(w);
            return;
        }
        if(static_cast<IncomingSlot*>(w->incoming)->count==1)queueGroups(w);
    }else if(kind==2){
        readArea(w,static_cast<volatile AlternateSlot*>(w->incomingAlt)->image);
    }
    w->kind=0;
    w->row=0;
    U next=static_cast<volatile World*>(w)->queued;
    if(next){
        static_cast<volatile World*>(w)->queued=--next;
        Job* job=w->jobs+next;
        startRead(w,job);
        if(!w->ticket)signalLoaded(w);
    }else signalPending(w);
}
}
