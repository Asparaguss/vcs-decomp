#ifndef VCS_POINTER_LIST_HPP
#define VCS_POINTER_LIST_HPP
#include "store.hpp"
#include "placement.hpp"
namespace clean_vectors {
using namespace clean_heap;
using clean_buckets::retryAllocation;
static inline const U& greaterCount(const U& a,const U& b)
{
    return a<b?b:a;
}
template<class T> struct PointerList {
    T **begin,**end,**limit;
    U size()const{return end-begin;}
    T*& operator[](U i){return begin[i];}
    static inline T** storage(U count)
    {
        void* p=0;
        if(count){
            U bytes=count*sizeof(T*);
            p=allocateBytes(bytes);
            if(!p)p=retryAllocation(bytes);
        }
        return static_cast<T**>(p);
    }
    static inline T** copyPointers(T** first,T** last,T** dest)
    {
        if(last==first)return dest;
        U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
        return reinterpret_cast<T**>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
    }
    static inline T** fillPointers(T** first,U n,T* const& value)
    {
        for(;n;--n)*first++=value;
        return first;
    }
    static inline void destroyRange(T**,T**,const Kind&){}
    static inline void finish(T** first,T** stop)
    {
        const Kind& tag=Kind();
        destroyRange(first,stop,tag);
    }
    static inline void release(T** p)
    {
        if(p)releaseBytes(reinterpret_cast<Byte*>(p));
    }
    inline void grow(T** stop,U n,T* const& value,const Kind&)
    {
        U old=end-begin;
        U count=old+greaterCount(old,n);
        T** fresh=storage(count);
        T** dest=copyPointers(begin,stop,fresh);
        dest=fillPointers(dest,n,value);
        finish(begin,end);
        release(begin);
        begin=fresh;
        T** next=fresh+count;
        end=dest;
        limit=next;
    }
    inline void append(T* const& p)
    {
        if(end!=limit){
            new(static_cast<void*>(end)) T*(p);
            ++end;
        }else{
            grow(end,1,p,Kind());
        }
    }
};
 }
#endif
