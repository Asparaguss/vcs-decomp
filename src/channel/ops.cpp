#include "manager.hpp"
namespace clean_read {
extern "C" {
void lockChannels(Reader* r){waitOne(r->semaphore,1,0);}
void unlockChannels(Reader* r){signalOne(r->semaphore,1);}
void waitReadIdle(Reader* r){waitReadBits(r->event,4,0,0,0);}
void normalizeReadName(char* out,const char* path){
    char* end=out;
    while(*path){
        char ch=*path++;
        if(ch=='\\')ch='/';
        else if(ch>='a' && ch<='z')ch-=32;
        *out++=ch;
        if(ch!=' ')end=out;
    }
    *end=0;
}
U acquireChannel(Reader* r,const char* path){
    Channel* ch=0;
    lockChannels(r);
    if(r->freeChannel){
        char name[512];
        normalizeReadName(name,path);
        NameEntry* entry=findPathEntry(name);
        if(entry){
            ch=r->freeChannel;
            r->freeChannel=ch->next;
            ch->position=0;
            ch->sector=entry->offset;
            ch->length=entry->length;
        }
    }
    unlockChannels(r);
    return U(ch);
}
void returnChannel(Reader* r,U handle){
    Channel* c=reinterpret_cast<Channel*>(handle);
    lockChannels(r);
    c->next=r->freeChannel;
    r->freeChannel=c;
    unlockChannels(r);
}
int seekPosition(Reader*,U handle,U offset,int origin){
    Channel* c=reinterpret_cast<Channel*>(handle);
    int position=int(offset);
    if(origin==2)position=c->length-position;
    else if(origin==1)position=c->position+position;
    int negative=position<0;
    int result=negative?0:(position>int(c->length)?int(c->length):position);
    c->position=result;
    return result;
}
U channelLength(Reader*,U handle){return reinterpret_cast<Channel*>(handle)->length;}
U channelPosition(Reader*,U handle){return reinterpret_cast<Channel*>(handle)->position;}
int blockingRead(Reader* r,U handle,void* data,U count){
    U key=queueRead(r,reinterpret_cast<Channel*>(handle),data,count,0,0,0);
    if(currentThread()==r->owner)empty_08939a10(r,key,&mainReadTag);
    else empty_08939a10(r,key,otherReadTag);
    return waitTicket(r,reinterpret_cast<Ticket*>(key));
}
void expediteTicket(Reader* r,U key){
    Ticket* ticket=reinterpret_cast<Ticket*>(key);
    lockChannels(r);
    ticket->deadline=readClock;
    r->urgent=ticket;
    unlockChannels(r);
}
int hasPendingReads(Reader* r){
    lockChannels(r);
    int result=!Byte(r->pending.next==first(&r->pending));
    unlockChannels(r);
    return result;
}
Byte readerBlocked(Reader* r){
    return r->busy || r->stop || !r->ready;
}
}
}
