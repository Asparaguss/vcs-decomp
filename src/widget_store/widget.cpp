#include "front.hpp"
namespace clean_front {
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::moveStorage;
using clean_vectors::Kind;
typedef Widget* Item;

// Storage belongs to the list. Existing widgets survive replacement of the array.

static inline void* bytesFor(U size)
{
    void* memory=allocateBytes(size);
    if(!memory)memory=retryAllocation(size);
    return memory;
}
static inline Item* reserveItems(U count)
{
    return count?static_cast<Item*>(bytesFor(count*sizeof(Item))):0;
}
static inline void releaseItems(Item* old)
{
    if(old)releaseBytes(reinterpret_cast<Byte*>(old));
}
static inline void destroyRange(Item*,Item*,const Kind&){}
static inline void finish(Item* first,Item* end)
{
    const Kind& tag=Kind();
    destroyRange(first,end,tag);
}
static inline Item* copyItems(Item* first,Item* last,Item* dest)
{
    if(last==first)return dest;
    U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
    return reinterpret_cast<Item*>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
}
static inline Item* fillItems(Item* first,U n,const Item& input)
{
    for(;n;--n)*first++=input;
    return first;
}
static inline const U& maxCount(const U& a,const U& b)
{
    return a<b?b:a;
}
static inline void grow(Front* self,Item* position,U n,const Item& item,const Kind&)
{
    U length=self->widgets.end-self->widgets.begin;
    U count=length+maxCount(length,n);
    Item* fresh=reserveItems(count);
    Item* dest=copyItems(self->widgets.begin,position,fresh);
    dest=fillItems(dest,n,item);
    finish(self->widgets.begin,self->widgets.end);
    releaseItems(self->widgets.begin);
    self->widgets.begin=fresh;
    Item* limit=fresh+count;
    self->widgets.end=dest;
    self->widgets.limit=limit;
}
static inline void constructAt(Item* p,const Item& item){if(p)*p=item;}
static inline void append(Front* self,const Item& item)
{
    if(self->widgets.end!=self->widgets.limit){
        constructAt(self->widgets.end,item);
        ++self->widgets.end;
    }else{
        grow(self,self->widgets.end,1,item,Kind());
    }
}
extern "C" void appendWidget(Front* self,Widget* item)
{
    append(self,item);
}
}
