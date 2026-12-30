#include "allocator.hpp"
namespace clean_heap {
extern "C" void* allocateAlignedSpan(Block* block,U bytes,U alignment,Block** owner){
    U offset=U(&block->links)&(alignment-1);
    if(!offset)return allocateSpan(block,bytes,owner);
    offset=alignment-offset;
    if(offset<sizeof(Block)){
        spanMarker(block,0);
        Block* before=block->previous();
        spanMarker(before,0);
        splitAllocation(before,before->size-PAYLOAD_OFFSET+offset,owner);
        return allocateSpan(before->following(),bytes,owner);
    }
    splitAllocation(block,offset-PAYLOAD_OFFSET,owner);
    return allocateSpan(block->following(),bytes,owner);
}

extern "C" void releaseSpan(Block* block,Block** owner){
    spanMarker(block,0);
    block->flags|=Available;
    block->flags&=~0x10000000u;
    if(block->afterFree())joinRight(block);
    else {
        U& next=block->following()->flags;
        next|=Previous;
    }
    if(block->beforeFree()){
        Block* left=block->previous();
        Block* after=block->following();
        after->flags=(after->flags+left->size)|Previous;
        left->size+=block->size;
        if(block->afterFree())left->flags|=Next;
        detachSpan(left);
        insertSpan(left,owner);
        spanMarker(left,0);
    }else{
        if(block->flags&Span){
            U& left=block->previous()->flags;
            left|=Next;
        }
        insertSpan(block,owner);
        spanMarker(block,0);
    }
}

static inline Block* nextBlock(Block* b){
    return reinterpret_cast<Block*>(reinterpret_cast<Byte*>(b)+b->size);
}
extern "C" void splitAllocation(Block* block,U payload,Block** owner){
    if(payload<sizeof(Block)-PAYLOAD_OFFSET)payload=sizeof(Block)-PAYLOAD_OFFSET;
    U remainder=(payload+PAYLOAD_OFFSET)%64;
    if(remainder){
        remainder=64-remainder;
        payload+=remainder;
    }
    if(payload==block->size-PAYLOAD_OFFSET)return;
    if(block->afterFree())joinRight(block);
    U rest=block->size-PAYLOAD_OFFSET-payload;
    if(rest>=sizeof(Block)){
        if(block->available())detachSpan(block);
        // Preserve the old extent so the block beyond the new tail can be relinked.
        U length=block->size;
        block->size=block->length()-rest;
        Block* after=reinterpret_cast<Block*>(reinterpret_cast<Byte*>(block)+length);
        block->following()->size=rest;
        nextBlock(block)->flags=block->length()|Available|(block->flags&Next)|(block->available()?Previous:0);
        block->flags|=Next;
        after->flags-=block->size;
        after->flags|=Previous;
        insertSpan(block->following(),owner);
        if(block->available())insertSpan(block,owner);
    }
}
}
