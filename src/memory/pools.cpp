#include "allocator.hpp"
namespace clean_heap {
extern "C" {
// 08aa70f8. Link the last complete slot to the old free list.
void chainPages(Pool* pool,Byte* pages,U bytes)
{
    void* previous=pool->first;
    pool->committed+=bytes;
    pool->first=pages;
    Byte* cursor=pages;
    while(cursor<=pages+bytes-2*pool->stride){
        Byte* next=cursor+pool->stride;
        *reinterpret_cast<Byte**>(cursor)=next;
        cursor=next;
    }
    *reinterpret_cast<void**>(cursor)=previous;
}
}
}
