#include "allocator.hpp"
namespace clean_heap {
extern "C" Heap* resetArena(Heap* h){
    h->reclaim=defaultReclaim;
    h->root=0;
    h->first=0;
    h->terminal=0;
    h->top=0;
    h->returned=0;
    return h;
}

// Each page belongs to the pool recorded from the high address downward.
static inline Pool* owningPool(Heap* h,Byte* p){
    return h->owner[(U(h->top-p)-1)>>10];
}
static inline Block* payloadHeader(Byte* p){
    return reinterpret_cast<Block*>(p-PAYLOAD_OFFSET);
}
extern "C" void releaseImage(Heap* h,Byte* p){
    if(!p)return;
    if(p>=reinterpret_cast<Byte*>(h->terminal)){
        Pool* pool=owningPool(h,p);
        *reinterpret_cast<void**>(p)=pool->first;
        pool->first=p;
    }else{
        Block* block=payloadHeader(p);
        h->used-=block->size;
        releaseSpan(block,&h->root);
    }
}
extern "C" U allocationSize(Heap* h,Byte* p){
    if(p>=reinterpret_cast<Byte*>(h->terminal))
        return owningPool(h,p)->stride;
    Block* block=payloadHeader(p);
    spanMarker(block,U(h->terminal));
    return block->size-PAYLOAD_OFFSET;
}

static inline bool movable(U flags){return (flags&0x10000000u)!=0;}
extern "C" int countImmovable(Heap* h){
    Block* block=reinterpret_cast<Block*>(h->first);
    int count=0;
    if(!block)return -1;
    for(Block* end=h->terminal;block!=end;){
        U flags=block->flags;
        if(!block->available()){
            if(!movable(flags))++count;
        }
        block=block->following();
    }
    return count;
}
}
