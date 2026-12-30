#include "../actions_core/actions.hpp"
#include "../vectors/store.hpp"
namespace clean_actions {
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::moveStorage;
using clean_vectors::Kind;

static inline void* bytesFor(U size)
{
    void* memory=allocateBytes(size);
    if(!memory)memory=retryAllocation(size);
    return memory;
}
template<class T> static inline T* reserveItems(U count)
{
    return count?static_cast<T*>(bytesFor(count*sizeof(T))):0;
}
template<class T> static inline void releaseItems(T* old)
{
    if(old)releaseBytes(reinterpret_cast<Byte*>(old));
}
template<class T> static inline void destroyRange(T*,T*,const Kind&){}
template<class T> static inline void finish(T* first,T* end)
{
    const Kind& tag=Kind();
    destroyRange(first,end,tag);
}
template<class T> static inline T* copyItems(T* first,T* last,T* dest)
{
    if(last==first)return dest;
    U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
    return reinterpret_cast<T*>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
}
template<class T> static inline T* fillItems(T* first,U n,const T& input)
{
    for(;n;--n)*first++=input;
    return first;
}
static inline const U& maxCount(const U& a,const U& b)
{
    return a<b?b:a;
}
template<class T,class List> static inline void grow(List* self,T* position,U n,const T& item,const Kind&)
{
    U length=self->last-self->first;
    U count=length+maxCount(length,n);
    T* fresh=reserveItems<T>(count);
    T* dest=copyItems(self->first,position,fresh);
    dest=fillItems(dest,n,item);
    finish(self->first,self->last);
    releaseItems(self->first);
    self->first=fresh;
    T* limit=fresh+count;
    self->last=dest;
    self->limit=limit;
}
template<class T> static inline void constructAt(T* p,const T& item){if(p)*p=item;}
template<class T,class List> static inline void append(List* self,const T& item)
{
    if(self->last!=self->limit){
        constructAt(self->last,item);
        ++self->last;
    }else{
        grow(self,self->last,1,item,Kind());
    }
}
extern "C" {

void appendActor(State* state,Actor* actor)
{
    append(state,actor);
}
}
}
