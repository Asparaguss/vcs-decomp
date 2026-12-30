#include "retire.hpp"
namespace clean_slots {
extern "C" void retireSlots(World* w){
    if(!w->table)return;
    w->pendingIO=0;
    OutgoingSlot* slot=static_cast<OutgoingSlot*>(w->outgoing);
    if(slot->active){
        const Group* const* group=slot->firstGroup;
        const Group* const* end=group+slot->groupCount;
        if(group!=end){
            do{
                const Group* g=*group;
                if(!g)continue;
                const Binding* b=g->rows;
                const Binding* last=b+g->count;
                for(;b!=last;++b){
                    Resource& r=w->table->rows[b->token];
                    if(r.code==b->source){
                        r.code=0;
                        void* data=r.data;
                        if(data){
                            appendPending(w,data);
                            r.data=0;
                        }
                    }
                }
            }while(++group!=end);
            // A nonempty walk may have called appendPending. Reload the slot.
            slot=static_cast<OutgoingSlot*>(w->outgoing);
        }
        slot->active=0;
    }
    releaseAlternate(w);
}
}
