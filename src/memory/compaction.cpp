#include "allocator.hpp"
namespace clean_heap {
struct Move { U from,to,bytes; };
extern "C" {
extern int moveCount;
extern Move moves[256];
U slideBlocks(Heap*,Block*,U);
}
static inline bool mobile(U flags){return (flags&0x10000000u)!=0;}

// The first lowest-cost run wins. Keep the high-water mark of short
// runs and the final sufficiency check that survive in the PSP build.
extern "C" void compactRegion(Heap* h,int request){
    moveCount=0;
    U minimum=~0u,maximum=0;
    Block* first=0;
    Block* block=reinterpret_cast<Block*>(h->first);
    Block* end=h->terminal;
    while(block!=end){
        if(block->available()){
            int available=0;
            U cost=0;
            Block* scan=block;
            while(available<request && scan!=end){
                U bits=scan->flags;
                if(scan->available())available+=scan->size-PAYLOAD_OFFSET;
                else {
                    if(!mobile(bits))break;
                    cost+=scan->size-PAYLOAD_OFFSET;
                }
                scan=scan->following();
            }
            if(available<request){
                if(maximum<U(available))maximum=available;
                block=scan;
                continue;
            }
            if(cost<minimum){
                minimum=cost;
                first=block;
            }
        }
        block=block->following();
    }
    if(first && int(slideBlocks(h,first,request))>=request)return;
}
extern "C" void compactAll(Heap* h){
    moveCount=0;
    Block* block=reinterpret_cast<Block*>(h->first);
    for(;block!=h->terminal;block=block->following()){
        if(block->available())slideBlocks(h,block,0x7fffffffu);
    }
}
// Preserve the inclusive comparison. Even an address exactly at the
// upper end of a moved payload takes the first applicable adjustment.
extern "C" bool relocatePointer(Heap* h,U* field){
    U address=*field;
    if(address<U(h->first) || address>U(h->terminal))return false;
    for(Move* ptr=moves;ptr!=moves+moveCount;++ptr){
        Move& record=*ptr;
        U delta=address-record.from;
        if(delta<=record.bytes){
            *field=record.to+delta;
            return true;
        }
    }
    return false;
}
}
