#include "allocator.hpp"
namespace clean_heap {
extern "C" void* refillPool(Pool*,Heap*);
inline void* pop(Pool* pool,Heap* h){
    if(pool->first){
        void* result=pool->first;
        pool->first=*reinterpret_cast<void**>(result);
        return result;
    }
    return refillPool(pool,h);
}
// 08abe57c. Clear the complete slot when the heap requests zero filling.
extern "C" void* allocateImage(Heap* h,U bytes){
    if(!bytes)return 0;
    void* p;
    if(bytes<=256){
        Pool* pool=h->pools[((bytes+3)>>2)-1];
        p=pop(pool,h);
        if(h->clear)fillBytes(p,0,pool->stride);
    }else p=allocateBlock(h,bytes);
    return p;
}
// 08abe63c. Use the rounded size only for the pool lookup.
extern "C" void* allocateAligned(Heap* h,U bytes,U alignment){
    U rounded=(alignment+bytes-1)&~(alignment-1);
    if(rounded<=256){
        Pool* pool=h->pools[((rounded+3)>>2)-1];
        return pop(pool,h);
    }
    return allocateAlignedBlock(h,bytes,alignment);
}
}

