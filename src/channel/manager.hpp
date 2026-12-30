#ifndef VCS_CHANNEL_MANAGER_HPP
#define VCS_CHANNEL_MANAGER_HPP
#include "../readers/async_io.hpp"
#include "../collision/collision_exact.hpp"
namespace clean_read {
typedef unsigned char Byte;
typedef void (*Callback)(U);
using vcs::clean_collision::NameEntry;
using vcs::clean_collision::retainField;
using vcs::clean_collision::forgetField;
// A channel stores a free-list pointer until it owns a sector.
struct Channel {
    union {Channel* next; U sector;};
    U length,position;
};
struct Ticket;
struct TicketLink {Ticket* next; Ticket* previous;};
// A null next pointer marks completion until pollTicket recycles the slot.
struct Ticket {
    TicketLink link;
    void* buffer;
    Byte movable,pad[3];
    Channel* channel;
    U offset,bytes,done,deadline;
    int priority;
    U result;
    Byte waiting,reserved[3];
    Callback callback;
    int linked(){if(!link.next)return 0;return 1;}
};
struct Reader {
    U prefix,methods,owner,semaphore,file,thread,event;
    U reserved[3];
    Byte start,pause,running,ready,busy,stop,state,extra;
    Channel channels[16];
    Ticket tickets[128];
    Channel* freeChannel;
    TicketLink freeReads,pending;
    Ticket *current,*urgent;
    U tail;
};
typedef char sizes[sizeof(Channel)==12 && sizeof(Ticket)==52 && sizeof(Reader)==6928 ? 1 : -1];
extern "C" {
extern void* service_08bb3474;
void createService_08b6b650();
extern U readClock;
extern const char mainReadTag,otherReadTag[];
NameEntry* findPathEntry(const char*);
void signalOne(U,int);
void waitOne(U,int,void*);
void setBits(U,U);
int waitReadBits(U,U,U,U*,U*);
int serviceEvents();
void advanceDevice();
U currentThread();
void empty_08939a10(void*,U,const char*);
Byte readByte_08939a18(const Byte*);
Reader* channelManager();
Reader* ensureChannels();
void normalizeReadName(char*,const char*);
void lockChannels(Reader*);
void unlockChannels(Reader*);
U acquireChannel(Reader*,const char*);
void returnChannel(Reader*,U);
int seekPosition(Reader*,U,U,int);
U channelLength(Reader*,U);
U channelPosition(Reader*,U);
int blockingRead(Reader*,U,void*,U);
U queueRead(Reader*,Channel*,void*,U,int,Callback,Byte);
void cancelTicket(Reader*,Ticket*);
int pollTicket(Reader*,Ticket*,int*);
int waitTicket(Reader*,Ticket*);
void expediteTicket(Reader*,U);
int hasPendingReads(Reader*);
Byte readerBlocked(Reader*);
void waitReadIdle(Reader*);
void pauseReads(Reader*,U,Byte);
}
inline Reader* reader(){
    if(!service_08bb3474)createService_08b6b650();
    return static_cast<Reader*>(service_08bb3474);
}
inline Ticket* first(TicketLink* link){
    // The intrusive-list owner expression also applies to the sentinel.
    return reinterpret_cast<Ticket*>(reinterpret_cast<Byte*>(link)-reinterpret_cast<U>(&reinterpret_cast<Ticket*>(0)->link));
}
inline void unlink(Ticket* t){
    t->link.next->link.previous=t->link.previous;
    t->link.previous->link.next=t->link.next;
    t->link.next=0;
}
inline void append(TicketLink* list,Ticket* t){
    Ticket* head=first(list);
    Ticket* last=head->link.previous;
    t->link.next=head;
    t->link.previous=last;
    head->link.previous->link.next=t;
    head->link.previous=t;
}
}
#endif
