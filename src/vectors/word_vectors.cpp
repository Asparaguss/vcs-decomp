#include "store.hpp"
namespace clean_vectors {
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

// The guest retains the copies of the empty category objects.
static inline Kind selectKind(){return Kind();}
static inline void checkCopy(const Kind& type){Kind copy(type);(void)copy;}
static inline void transfer(U* first,U* last,U* dest,const Kind&)
{
    if(last!=first)moveStorage(dest,first,reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first));
}
template<Kind (*category)()> static inline void copyRange(U* first,U* last,U* dest,const Kind&)
{
    transfer(first,last,dest,(checkCopy(Kind()),category()));
}
template<Kind (*category)()> static inline void copyValues(U* first,U* last,U* dest,const Kind&)
{
    copyRange<category>(first,last,dest,selectKind());
}
template<Kind (*category)()> static inline void createRange(U* first,U* last,U* dest)
{
    const Kind& tag=Kind();
    copyValues<category>(first,last,dest,tag);
}
template<Kind (*category)()> static inline U* duplicate(U n,U* first,U* last)
{
    U* fresh=storage(n);
    createRange<category>(first,last,fresh);
    return fresh;
}
template<Kind (*category)()> static inline void reserve(Store* self,U n)
{
    if(self->capacity()<n){
        U size=self->size();
        U* fresh;
        if(self->first){
            fresh=duplicate<category>(n,self->first,self->end);
            finish(self->first,self->end);
            release(self->first);
        }else fresh=storage(n);
        U* end=fresh+size;
        U* limit=fresh+n;
        self->first=fresh;
        self->end=end;
        self->limit=limit;
    }
}
extern "C" {
void reserveVector_08b664e8(Store* self,U n){reserve<zeroByte_08821bd8>(self,n);}
void reserveVector_08b67ab4(Store* self,U n){reserve<zeroByte_0887f7f0>(self,n);}
void reserveVector_08b685a0(Store* self,U n){reserve<zeroByte_088b7308>(self,n);}
}
}

