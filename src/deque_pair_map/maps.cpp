#include "../vectors/store.hpp"
namespace clean_deque_pair_map {
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::Kind;
using clean_vectors::moveStorage;
// Typed import of the one-byte pointer-copy category at 08a9a6b8.
// The leaf has no inputs and returns zero in v0. Its code is identical
// to the Kind services used by reserveVector and insertWords.
extern "C" Kind pairMapCategory();

struct Storage {
    static inline void* getBytes(U bytes){
        void* p=allocateBytes(bytes);
        if(!p)p=retryAllocation(bytes);
        return p;
    }
    static inline const U& greaterCount(const U& a,const U& b){
        return a<b?b:a;
    }
    static inline Kind selectKind(){return Kind();}
    static inline void checkCopy(const Kind& type){Kind copy(type);(void)copy;}

    struct Item { U words[2]; };
    enum { Elements=128/sizeof(Item) };
    struct Cursor {
        Item *current,*first,*limit;
        Item **slot;
        void select(Item** node){
            Item* block=*node;
            slot=node;
            first=block;
            limit=first+Elements;
        }
    };
    struct Deque {
        Cursor begin,end;
        Item** map;
        U capacity;
    };
    typedef char validLayout[sizeof(Cursor)==16 && sizeof(Deque)==40 && sizeof(Item)*Elements==128?1:-1];

    static inline Item** storage(U count){
        return count?static_cast<Item**>(getBytes(count*sizeof(Item*))):0;
    }
    static inline void dispose(Item** p){
        if(p)releaseBytes(reinterpret_cast<Byte*>(p));
    }

    static inline Item** transfer(Item** first,Item** last,Item** dest,const Kind&){
        if(last==first)return dest;
        U bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
        return reinterpret_cast<Item**>(static_cast<Byte*>(moveStorage(dest,first,bytes))+bytes);
    }
    static inline void reverseTransfer(Item** first,Item** last,Item** output,const Kind&){
        int bytes=reinterpret_cast<Byte*>(last)-reinterpret_cast<Byte*>(first);
        if(bytes>0)moveStorage(reinterpret_cast<Byte*>(output)-bytes,first,bytes);
    }
    static inline Item** copyRange(Item** first,Item** last,Item** dest,const Kind&){
        return transfer(first,last,dest,(checkCopy(Kind()),pairMapCategory()));
    }
    static inline void copyBack(Item** first,Item** last,Item** output,const Kind&){
        reverseTransfer(first,last,output,(checkCopy(Kind()),pairMapCategory()));
    }

    static inline Item** copy(Item** first,Item** last,Item** dest){
        return copyRange(first,last,dest,selectKind());
    }
    static inline void copyBackward(Item** first,Item** last,Item** output){
        copyBack(first,last,output,selectKind());
    }
};

// Live map slots form a nonempty interval, end.slot included. Counts and byte
// extents must fit the target arithmetic. Allocation succeeds after any retry.
// A move can overlap in either direction. Only the map, never its blocks,
// is replaced. Both logical item positions remain valid.
extern "C" void growPairDequeMap(Storage::Deque* self,U add,bool front)
{
    U live=self->end.slot-self->begin.slot+1;
    U needed=live+add;
    Storage::Item** start;
    if(self->capacity>2*needed){
        start=self->map+(self->capacity-needed)/2+(front?add:0);
        if(start<self->begin.slot)
            Storage::copy(self->begin.slot,self->end.slot+1,start);
        else
            Storage::copyBackward(self->begin.slot,self->end.slot+1,start+live);
    }else{
        U capacity=self->capacity+Storage::greaterCount(U(self->capacity),add)+2;
        Storage::Item** fresh=Storage::storage(capacity);
        start=fresh+(capacity-needed)/2+(front?add:0);
        Storage::copy(self->begin.slot,self->end.slot+1,start);
        Storage::dispose(self->map);
        self->map=fresh;
        self->capacity=capacity;
    }
    self->begin.select(start);
    self->end.select(start+live-1);
}
}
