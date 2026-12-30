#include "../vectors/store.hpp"
namespace clean_deque {
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::Kind;

// A map spans whole 128-byte blocks, including the end cursor's block.
// An unsuccessful first allocation must retry to success or never return.
struct Storage {
    static inline void* getBytes(U bytes)
    {
        void* p=allocateBytes(bytes);
        if(!p)p=retryAllocation(bytes);
        return p;
    }
    static inline void* getCount(U count,U width)
    {
        return count?getBytes(count*width):0;
    }
    static inline const U& greaterCount(const U& a,const U& b)
    {
        return a<b?b:a;
    }
};

namespace pair_storage {
// Eight bytes per item. These operations only manage storage and cursors.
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

extern "C" void allocatePairBlocks(Deque*,Item** first,Item** last)
{
    Item** slot=first;
    for(;slot<last;++slot)
        *slot=static_cast<Item*>(Storage::getCount(Elements,sizeof(Item)));
}

extern "C" void initPairDeque(Deque* self,U size)
{
    U blocks=size/Elements+1;
    self->capacity=Storage::greaterCount(8,blocks+2);
    self->map=static_cast<Item**>(Storage::getCount(self->capacity,sizeof(Item*)));
    Item** first=self->map+(self->capacity-blocks)/2;
    Item** last=first+blocks;
    allocatePairBlocks(self,first,last);
    Deque& view=*self;
    view.begin.select(first);
    view.end.select(last-1);
    self->begin.current=self->begin.first;
    self->end.current=self->end.first+size%Elements;
}

// Clearing retains the first block and its logical beginning.
struct Items {
    // The pair is trivial. Destruction walks live items without changing their bytes.
    static inline void destroyRange(Item* first,Item* last,const Kind&)
    {
        for(;first!=last;++first){}
    }
    static inline void destroy(Item* first,Item* last){destroyRange(first,last,Kind());}
    static inline void dispose(Item* p)
    {
        if(p)releaseBytes(reinterpret_cast<Byte*>(p));
    }
};
extern "C" void clearPairDeque(Deque* self)
{
    for(Item** p=self->begin.slot+1;p<self->end.slot;++p){
        Items::destroy(*p,*p+Elements);
        Items::dispose(*p);
    }
    if(self->begin.slot!=self->end.slot){
        Items::destroy(self->begin.current,self->begin.limit);
        Items::destroy(self->end.first,self->end.current);
        Items::dispose(self->end.first);
    }else{
        Items::destroy(self->begin.current,self->end.current);
    }
    self->end=self->begin;
}
}

namespace word_storage {
typedef U Item;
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
extern "C" void allocateWordBlocks(Deque*,Item**,Item**);

extern "C" void initWordDeque(Deque* self,U size)
{
    U blocks=size/Elements+1;
    self->capacity=Storage::greaterCount(8,blocks+2);
    self->map=static_cast<Item**>(Storage::getCount(self->capacity,sizeof(Item*)));
    Item** first=self->map+(self->capacity-blocks)/2;
    Item** last=first+blocks;
    allocateWordBlocks(self,first,last);
    Deque& view=*self;
    view.begin.select(first);
    view.end.select(last-1);
    self->begin.current=self->begin.first;
    self->end.current=self->end.first+size%Elements;
}
}
}
