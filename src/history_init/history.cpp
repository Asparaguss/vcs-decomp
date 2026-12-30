#include "history.hpp"
#include "../vectors/store.hpp"
#include "../vectors/placement.hpp"
namespace clean_channels {
using clean_heap::U;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::Kind;
using clean_vectors::moveStorage;
extern "C" {
extern const U vtable_08ba6850[];
extern History **historyBegin,**historyEnd,**historyLimit;
History* initHistoryBase(History*);
}
}
using namespace clean_channels;
static inline const U& greaterCount(const U& a,const U& b)
{
    return a<b?b:a;
}
static inline History** storage(U count)
{
    void* p=0;
    if(count){
        U bytes=count*sizeof(History*);
        p=allocateBytes(bytes);
        if(!p)p=retryAllocation(bytes);
    }
    return static_cast<History**>(p);
}
static inline History** copyHistory(History** first,History** last,History** dest)
{
    if(last==first)return dest;
    U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
    return reinterpret_cast<History**>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
}
static inline History** fillHistory(History** first,U n,History* const& value)
{
    for(;n;--n)*first++=value;
    return first;
}
static inline void destroyRange(History**,History**,const Kind&){}
static inline void finish(History** first,History** end)
{
    const Kind& tag=Kind();
    destroyRange(first,end,tag);
}
static inline void release(History** p)
{
    if(p)releaseBytes(reinterpret_cast<Byte*>(p));
}
static inline void grow(History** end,U n,History* const& value,const Kind&)
{
    U old=historyEnd-historyBegin;
    U count=old+greaterCount(old,n);
    History** fresh=storage(count);
    History** dest=copyHistory(historyBegin,end,fresh);
    dest=fillHistory(dest,n,value);
    finish(historyBegin,historyEnd);
    release(historyBegin);
    historyBegin=fresh;
    History** limit=fresh+count;
    historyEnd=dest;
    historyLimit=limit;
}
static inline void appendHistory(History* const& h)
{
    if(historyEnd!=historyLimit){
        new(static_cast<void*>(historyEnd)) History*(h);
        ++historyEnd;
    }else{
        grow(historyEnd,1,h,Kind());
    }
}
extern "C" History* initHistory(History* self)
{
    initHistoryBase(self);
    self->methods=vtable_08ba6850;
    History* value=self;
    appendHistory(value);
    return self;
}
