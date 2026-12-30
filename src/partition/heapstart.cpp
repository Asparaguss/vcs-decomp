#include "../memory/allocator.hpp"
namespace clean_heap {
// Same service as trimTail, 08abf1f8. SNC changes register allocation with this spelling.
extern "C" Byte* allocateTail(Heap*,U);
extern "C" void initPartition(Heap* h,Byte* base,U bytes,U pageSpace){
    Block* first=startRegion(base,bytes,&h->root);
    h->first=reinterpret_cast<Byte*>(first);
    h->capacity=bytes-(reinterpret_cast<Byte*>(first)-base);
    h->terminal=first->following();
    h->used=0;
    h->clear=false;
    h->returned=0;
    h->ownerBytes=pageSpace;
    h->owner=reinterpret_cast<Pool**>(allocateTail(h,(pageSpace>>10)*sizeof(Pool*)));
    Pool* pool=reinterpret_cast<Pool*>(allocateTail(h,22*sizeof(Pool)));
    Pool** out=h->pools;
    U size=4;
    U stride=0;
    while(size<=256){
        U previous=stride;
        Pool* p;
        if(size<=16){
            stride=(size+3)&~3u;
            p=pool+((stride>>2)-1);
        }else if(size<=64){
            stride=(size+7)&~7u;
            p=pool+((stride>>3)+1);
        }else{
            stride=(size+15)&~15u;
            p=pool+((stride>>4)+5);
        }
        *out=p;++out;
        size+=4;
        if(stride!=previous)if(p){
            p->stride=stride;
            p->first=0;
            p->committed=0;
        }
    }
    h->top=allocateTail(h,(U(h->terminal)+8)&1023);
}
}
