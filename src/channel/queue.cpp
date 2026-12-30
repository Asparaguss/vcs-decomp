#include "manager.hpp"
namespace clean_read {
extern "C" {
U queueRead(Reader* r,Channel* channel,void* data,U count,int delay,Callback callback,Byte movable){
    lockChannels(r);
    if(Byte(r->freeReads.next==first(&r->freeReads))){
        unlockChannels(r);
        return 0;
    }
    U left=channel->length-channel->position;
    if(left<count)count=left;
    Ticket* ticket=r->freeReads.next;
    ticket->buffer=data;
    ticket->movable=movable;
    if(movable)retainField(&ticket->buffer,0,1);
    ticket->channel=channel;
    ticket->offset=channel->position;
    ticket->bytes=count;
    ticket->done=0;
    ticket->result=0;
    ticket->callback=callback;
    ticket->waiting=0;
    ticket->priority=0;
    // The zero deadline is a sentinel. Nonzero delays use the guest clock.
    if(delay)delay=readClock+delay;
    ticket->deadline=delay;
    unlink(ticket);
    append(&r->pending,ticket);
    channel->position+=count;
    setBits(r->event,1);
    unlockChannels(r);
    return U(ticket);
}
void cancelTicket(Reader* r,Ticket* t){
    lockChannels(r);
    if(t && t->linked()){
        if(r->current!=t){
            if(t->priority>=3)r->busy=0;
            t->result=t->done;
            unlink(t);
            // The callback may poll and release this very ticket.
            if(t->callback){
                unlockChannels(r);
                t->callback(U(t));
                return;
            }
        }else t->bytes=0; // The current ticket still belongs to the I/O worker.
    }
    unlockChannels(r);
}
int pollTicket(Reader* r,Ticket* t,int* result){
    int complete=0;
    lockChannels(r);
    if(!t->linked()){
        complete=1;
        if(result)*result=t->result;
        t->channel=0;
        forgetField(&t->buffer,0);
        append(&r->freeReads,t);
    }
    unlockChannels(r);
    return complete;
}
int waitTicket(Reader* r,Ticket* t){
    lockChannels(r);
    t->waiting=1;
    unlockChannels(r);
    for(;;){
        if(currentThread()==r->owner){
            serviceEvents();
            advanceDevice();
        }
        int result;
        if(pollTicket(r,t,&result))return result;
        setBits(r->event,1);
        U timeout=1000;
        waitReadBits(r->event,2,32,0,&timeout);
    }
}
}
}
