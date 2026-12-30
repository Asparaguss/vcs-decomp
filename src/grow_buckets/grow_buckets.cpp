#include "../buckets/types.hpp"
namespace clean_buckets {
extern "C" void* retryAllocation(U);
extern "C" U allocationCapacity(Set*,U);

static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline void freeSlots(Node** p)
{
    if(p)releaseBytes(reinterpret_cast<Byte*>(p));
}
struct ValueTag {};
static inline void finish(Node**,Node**,const ValueTag&){}
static inline Node** fill(Node** first,U count,Node* const& value,const ValueTag&)
{
    for(;count;--count)*first++=value;
    return first;
}
static inline Node** fillSlots(Node** first,U count,Node* const& value)
{
    const ValueTag& tag=ValueTag();
    return fill(first,count,value,tag);
}
struct SlotAllocator {
    SlotAllocator(){}
    Node** allocate(U n) const {return n?static_cast<Node**>(getBytes(n*sizeof(Node*))):0;}
};
static inline void clearRange(Node** first,Node** end)
{
    const ValueTag& tag=ValueTag();
    finish(first,end,tag);
}
static inline Node** swapRanges(Buckets* a,Buckets* b)
{
    Node** first=a->first;
    Node** end=a->end;
    a->first=b->first;
    Node** newEnd=b->end;
    b->first=first;
    Node** oldLimit=a->limit.slots;
    a->end=newEnd;
    b->end=end;
    Bounds temp={oldLimit};
    a->limit=b->limit;
    Node** old=temp.slots;
    Node** released=b->first;
    b->limit.slots=old;
    return released;
}
static inline void initSlots(Buckets* b,U count,Node* const& value,const SlotAllocator& allocator)
{
    b->first=0;
    b->end=0;
    b->limit.slots=0;
    Node** slots=allocator.allocate(count);
    b->first=slots;
    b->end=slots;
    b->limit.slots=slots+count;
    b->end=fillSlots(slots,count,value);
}
extern "C" void growBuckets(Set* self,U requested)
{
    U previous=self->nodes.size();
    if(requested>previous){
        U n=allocationCapacity(self,requested);
        if(n>previous){
            Buckets fresh;
            initSlots(&fresh,n,0,SlotAllocator());
            // Relink each existing node into its new bucket without allocating nodes.
            for(U i=0;i<previous;++i){
                Node* p=self->nodes.first[i];
                while(p){
                    U index=p->key%n;
                    self->nodes.first[i]=p->next;
                    p->next=fresh.first[index];
                    fresh.first[index]=p;
                    p=self->nodes.first[i];
                }
            }
            Node** first=swapRanges(&self->nodes,&fresh);
            clearRange(first,fresh.end);
            if(first)freeSlots(first);
        }
    }
}
}

