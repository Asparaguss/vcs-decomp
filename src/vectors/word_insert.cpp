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

static inline U* transfer(U* first,U* last,U* dest,const Kind&)
{
    if(last==first)return dest;
    U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
    return reinterpret_cast<U*>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
}
template<Kind (*category)()> static inline U* copyRange(U* first,U* last,U* dest,const Kind&)
{
    return transfer(first,last,dest,(checkCopy(Kind()),category()));
}
template<Kind (*category)()> static inline U* copyValues(U* first,U* last,U* dest,const Kind&)
{
    return copyRange<category>(first,last,dest,selectKind());
}
static inline void shiftRight(U* first,U* end,U* output,const Kind&)
{
    int bytes=reinterpret_cast<Byte*>(end)-reinterpret_cast<Byte*>(first);
    if(bytes>0)moveStorage(reinterpret_cast<Byte*>(output)-bytes,first,bytes);
}
static inline U* copyWords(U* first,U* last,U* dest)
{
    if(last==first)return dest;
    U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
    return reinterpret_cast<U*>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
}
static inline void fillRange(U* first,U* last,const U& value)
{
    while(first!=last)*first++=value;
}
static inline U* fillWords(U* first,U n,const U& value)
{
    for(;n;--n)*first++=value;
    return first;
}
static inline void createWords(U* first,U n,const U& value,const Kind&)
{
    fillWords(first,n,value);
}
static inline void createWords(U* first,U n,const U& value)
{
    const Kind& tag=Kind();
    createWords(first,n,value,tag);
}
static inline const U& greaterCount(const U& a,const U& b)
{
    return a<b?b:a;
}
static inline void grow(Store* self,U* position,U n,const U& value,const Kind&)
{
    // Reallocate to accommodate the larger of the old length and insertion count.
    U old=self->size();
    U count=old+greaterCount(old,n);
    U* fresh=storage(count);
    U* dest=copyWords(self->first,position,fresh);
    dest=fillWords(dest,n,value);
    dest=copyWords(position,self->end,dest);
    finish(self->first,self->end);
    release(self->first);
    self->first=fresh;
    U* limit=fresh+count;
    self->end=dest;
    self->limit=limit;
}
extern "C" void insertWords(Store* self,U* position,U n,const U& input)
{
    if(!n)return;
    if(static_cast<U>(self->limit-self->end)>=n){
        // Preserve the supplied word when it aliases the vector during the shift.
        U value=input;
        U tail=self->end-position;
        U* previous=self->end;
        if(tail>n){
            copyValues<zeroByte_0887f7f0>(self->end-n,self->end,self->end,Kind());
            self->end+=n;
            const Kind& adjust=Kind();
            shiftRight(position,previous-n,previous,adjust);
            fillRange(position,position+n,value);
        }else{
            createWords(self->end,n-tail,value);
            self->end+=n-tail;
            const Kind& prepare=Kind();
            copyValues<zeroByte_0887f7f0>(position,previous,self->end,prepare);
            self->end+=tail;
            fillRange(position,previous,value);
        }
    }else{
        const Kind& tag=Kind();
        grow(self,position,n,input,tag);
    }
}

}
