#include "types.hpp"
namespace clean_queue {
static inline Entry* follow(Entry* base,U index){return base+index;}
static inline Index indexOf(Entry* base,Entry* p){return p-base;}

extern "C" {
void detachEntry(Queue* q,int slot,Entry* item,Entry* previous,Entry* base)
{
    if(previous)previous->next=item->next;
    else {
        Byte* ptr=reinterpret_cast<Byte*>(q);
        int offset=slot+slot;
        *reinterpret_cast<Index*>(reinterpret_cast<Byte*>(U(ptr)+U(offset)))=
            indexOf(base,follow(base,item->next));
    }
    item->next=0;
}
}
}

