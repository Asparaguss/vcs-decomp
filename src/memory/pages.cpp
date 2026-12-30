#include "allocator.hpp"
namespace clean_heap {
extern "C" Byte* allocatePages(Heap* h,U bytes,Pool* pool){
    U count=(bytes+1023)>>10;
    Byte* memory;
    if(count==1 && h->returned){
        memory=h->returned;
        h->returned=*reinterpret_cast<Byte**>(memory);
    }else{
        if(U(h->top-(reinterpret_cast<Byte*>(h->terminal)+8))<h->ownerBytes){
            memory=trimTail(h,count<<10);
            if(!memory)return 0;
        }else return 0;
    }
    U i=(U(h->top)-1-U(memory))>>10;
    while(count--)h->owner[i--]=pool;
    return memory;
}
extern "C" void primePool(Heap* h,U size,U target){
    Pool* p=h->pools[((size+3)>>2)-1];
    target=(target-p->committed+1023)&~1023u;
    if(target){
        Byte* memory=allocatePages(h,target,p);
        chainPages(p,memory,target);
    }
}
extern "C" void* allocateSpan(Block* block,U bytes,Block** root){
    detachSpan(block);
    block->flags&=~(Available|0x10000000u);
    U& right=reinterpret_cast<Block*>(reinterpret_cast<Byte*>(block)+block->size)->flags;
    right&=~Previous;
    if(block->flags&Span){
        U& left=block->previous()->flags;
        left&=~Next;
    }
    splitAllocation(block,bytes,root);
    spanMarker(block,0);
    return reinterpret_cast<Byte*>(block)+8;
}
extern "C" void joinRight(Block* left){
    U size=left->size;
    Block* right=left->following();
    left->size+=right->size;
    U& after=left->following()->flags;
    after+=size;
    if(!left->following()->available())left->flags&=~Next;
    if(left->available()){
        U& state=left->following()->flags;
        state|=Previous;
    }else{
        U& state=left->following()->flags;
        state&=~Previous;
    }
    detachSpan(right);
}
}
