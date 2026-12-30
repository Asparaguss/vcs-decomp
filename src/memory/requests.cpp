#include "allocator.hpp"
namespace clean_heap {
extern "C" U unchargedSpace(Heap* h){
    return reinterpret_cast<Byte*>(h->terminal)-h->first-h->used;
}
extern "C" U largestSpace(Heap* h){
    return h->root?rightmostBlock(h->root)->size-PAYLOAD_OFFSET:0;
}
extern "C" void setFallback(Heap* h,Fallback handler){
    if(handler)h->reclaim=handler;
    else h->reclaim=defaultReclaim;
}
extern "C" Byte* trimTail(Heap* h,U bytes){
    Block* last=h->terminal->previous();
    if(last->length()<bytes+sizeof(Block))return 0;
    last->size-=bytes;
    h->terminal=last->following();
    h->terminal->size=0;
    h->terminal->flags=last->size|Previous;
    return reinterpret_cast<Byte*>(h->terminal)+8;
}
extern "C" Block* startRegion(Byte* start,U bytes,Block** owner){
    U header=PAYLOAD_OFFSET;
    U gap=(U(start)+header)%64;
    if(gap){
        U pad=64-gap;
        bytes-=pad;
        start=reinterpret_cast<Byte*>(U(start)-gap+64);
    }
    bytes-=header;
    bytes-=(bytes+header)%64;
    *owner=reinterpret_cast<Block*>(start);
    (*owner)->size=bytes;
    (*owner)->flags=Available;
    (*owner)->links.right=0;
    (*owner)->links.left=0;
    (*owner)->links.owner=owner;
    Block* end=reinterpret_cast<Block*>(reinterpret_cast<Byte*>(*owner)+(*owner)->size);
    end->size=0;
    end->flags=(*owner)->size|Previous;
    return *owner;
}
extern "C" void* allocateBlock(Heap* h,U bytes){
    if(h->root){
        Block* block=searchSpan(h->root,bytes);
        if(block){
            void* p=allocateSpan(block,bytes,&h->root);
            if(h->clear){
                fillBytes(p,0,block->size-PAYLOAD_OFFSET);
            }
            h->used+=block->size;
            return p;
        }
    }
    return h->reclaim(h,bytes);
}
extern "C" void* allocateAlignedBlock(Heap* h,U bytes,U alignment){
    if(h->root){
        Block* block=searchSpan(h->root,alignment+bytes-1);
        if(block){
            Block* before=block->previous();
            if(!before->available())h->used-=before->size;
            void* result=allocateAlignedSpan(block,bytes,alignment,&h->root);
            if(!before->available())h->used+=before->size;
            Block* allocated=reinterpret_cast<Block*>(reinterpret_cast<Byte*>(result)-PAYLOAD_OFFSET);
            U used=allocated->size;
            h->used+=used;
            return result;
        }
    }
    return h->reclaim(h,bytes);
}
extern "C" void initMain(Byte* address,U bytes){
    initPartition(&mainHeap,address,bytes,512*1024);
}
}
