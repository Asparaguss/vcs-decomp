#include "../vectors/store.hpp"
#include "../world_owner/world_owner.hpp"
namespace clean_world_owner {
inline Handle::~Handle(){
    Listener* listener=p;
    if(listener && !--listener->count)freeObject(reinterpret_cast<Byte*>(listener));
}
}
namespace clean_pointer_store {
using clean_world_owner::Handle;
using clean_world_owner::Kind;
using clean_world_owner::Array;
typedef Handle Entry;
typedef Array<Entry> Store;
typedef char Layout[sizeof(Entry)==4 && sizeof(Store)==12 ? 1 : -1];
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;

static inline U size(const Store* self){return self->end-self->first;}
static inline const U& greaterCount(const U& a,const U& b)
{
    return a<b?b:a;
}
static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline void* storage(U count,U stride)
{
    void* p=0;
    if(count)p=getBytes(count*stride);
    return p;
}
static inline void release(void* p)
{
    if(p)releaseBytes(static_cast<Byte*>(p));
}

static inline void construct(Entry* dest,const Entry& value)
{
    new(static_cast<void*>(dest)) Entry(value);
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest,const Kind&)
{
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Entry* fill(Entry* dest,U n,const Entry& value,const Kind&)
{
    for(;n;--n,++dest)construct(dest,value);
    return dest;
}
static inline void destroy(Entry* first,Entry* last,const Kind&)
{
    while(first!=last){
        if(first)first->~Entry();
        ++first;
    }
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(first,last,dest,tag);
}
static inline Entry* fill(Entry* dest,U n,const Entry& value)
{
    const Kind& tag=Kind();
    return fill(dest,n,value,tag);
}
static inline void destroy(Entry* first,Entry* last)
{
    const Kind& tag=Kind();
    destroy(first,last,tag);
}
static inline Entry* copySuffix(Store* self,Entry* position,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(position,self->end,dest,tag);
}
// A live range or the all-null empty sentinel, and a valid insertion point.
// The supplied handle may be in the old range. Retain all copies before
// destroying old owners. Require representable counts and successful growth.
extern "C" void growAreaListeners(Store* self,Entry* position,const Entry& value,const Kind&,U n,Byte atEnd)
{
    U old=size(self);
    U count=old+greaterCount(old,n);
    Entry* fresh=static_cast<Entry*>(storage(count,sizeof(Entry)));
    Entry* dest=transfer(self->first,position,fresh);
    if(n==1){
        construct(dest,value);
        ++dest;
    }else{
        dest=fill(dest,n,value);
    }
    if(!atEnd)dest=copySuffix(self,position,dest);
    destroy(self->first,self->end);
    release(self->first);
    Entry* limit=fresh+count;
    self->first=fresh;
    self->end=dest;
    self->limit=limit;
}
}
