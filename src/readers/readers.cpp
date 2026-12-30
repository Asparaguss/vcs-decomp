#include "readers.hpp"
namespace clean_read {
inline U issue(U file,void* target,U size,void(*done)(U)){
    return requestRead(file,target,size,500,done,0);
}

// A secondary image uses the alternate buffer directly. The previous
// ticket is serviced inside the semaphore in this path.
extern "C" void readSecondary(World* w,Area* r){
    if(!r)return;
    if(w->cancel)return;
    lockCell(w);
    if(w->ticket)serviceCell(w,1);
    w->kind=2;
    w->row=reinterpret_cast<Request*>(r);
    w->offset=r->offset;
    w->bytes=r->bytes;
    seekImage(w->file,w->offset,0);
    w->ticket=issue(w->file,static_cast<volatile World*>(w)->incomingAlt->image,w->bytes,areaCallback);
    tagRead(w->ticket,areaTag);
    clearBits(w->event,0);
    setBits(w->event,4);
    unlockCell(w);
}

// The primary path settles the ticket before locking. The staging
// cursor advances by the expanded size rounded up to 16 bytes.
extern "C" void readPrimary(World* w,Request* r){
    if(!r){
        static_cast<volatile World*>(w)->incoming->reset();
        return;
    }
    if(w->cancel)return;
    if(w->ticket)serviceCell(w,1);
    lockCell(w);
    w->kind=1;
    w->row=r;
    w->offset=r->offset;
    w->bytes=r->bytes;
    seekImage(w->file,w->offset,0);
    Byte* destination=static_cast<Byte*>(w->staging);
    Primary* slot=static_cast<Primary*>(static_cast<volatile World*>(w)->incoming);
    slot->records[slot->count++]=reinterpret_cast<Image*>(destination);
    w->staging=static_cast<Byte*>(w->staging)+((r->expanded+15)&~15u);
    w->ticket=issue(w->file,destination,w->bytes,sectorCallback);
    tagRead(w->ticket,sectorTag);
    clearBits(w->event,0);
    setBits(w->event,4);
    unlockCell(w);
}
}
