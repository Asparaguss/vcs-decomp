#include "../vectors/store.hpp"
#include "../vectors/placement.hpp"
namespace clean_vectors {
extern "C" void reserveVector_08b685a0(Store*,U);
}
namespace clean_directory_order {
using namespace clean_vectors;
struct Item {
    U before;
    const char* path;
    Byte other,disabled,tail[2];
};
struct Directory {
    Byte before[8];
    signed char flags;
    Byte gap[3];
    struct Entries { Item *first,*end,*limit; U size()const{return end-first;} } items;
    Byte middle[12];
    Store order;
    U selected;
};
typedef char validLayout[sizeof(Directory)==52 && sizeof(Item)==12 && sizeof(Store)==12 ? 1 : -1];
static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline U* storage(U count)
{
    return count?static_cast<U*>(getBytes(count*sizeof(U))):0;
}
static inline void release(U* p)
{
    if(p)releaseBytes(reinterpret_cast<Byte*>(p));
}
static inline void destroyRange(U*,U*,const Kind&){}
static inline void finish(U* first,U* end)
{
    const Kind& tag=Kind();
    destroyRange(first,end,tag);
}
static inline U* copyWords(U* first,U* last,U* dest)
{
    if(last==first)return dest;
    U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
    return reinterpret_cast<U*>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
}
static inline U* fillWords(U* first,U n,const U& value)
{
    for(;n;--n)*first++=value;
    return first;
}
static inline const U& greaterCount(const U& a,const U& b)
{
    return a<b?b:a;
}
static inline void grow(Store* self,U* position,U n,const U& value,const Kind&)
{
    U old=self->size();
    U count=old+greaterCount(old,n);
    U* fresh=storage(count);
    U* dest=copyWords(self->first,position,fresh);
    dest=fillWords(dest,n,value);
    finish(self->first,self->end);
    release(self->first);
    U* limit=fresh+count;
    self->first=fresh;
    self->end=dest;
    self->limit=limit;
}
static inline void append(Store& rows,const U& value){
    if(rows.end!=rows.limit){
        new(static_cast<void*>(rows.end))U(value);
        ++rows.end;
    }else{
        const Kind& tag=Kind();
        grow(&rows,rows.end,1,value,tag);
    }
}
static inline U* transfer(U* first,U* last,U* dest,const Kind&){
    return copyWords(first,last,dest);
}
static inline void erase(Store& order,U* first,U* last){
    const Kind& tag=Kind();
    U* next=transfer(last,order.end,first,tag);
    finish(next,order.end);
    order.end=next;
}
static inline void clear(Store& order){erase(order,order.first,order.end);}
static inline Byte empty(const Store& order){
    return order.first==order.end;
}

// Live, aligned item range. The word backing is disjoint from the items.
// The empty sentinel is permitted. Nonzero storage requests must succeed
// or be recovered by the allocation handler. Reserve provides capacity
// for every append while the item range remains unchanged.
extern "C" void resetDirectoryOrder(Directory* dir)
{
    clear(dir->order);
    reserveVector_08b685a0(&dir->order,dir->items.size());
    for(U i=0;i<dir->items.size();++i)append(dir->order,i);
    dir->selected=0;
    if(empty(dir->order))dir->flags&=~1;
}
}
