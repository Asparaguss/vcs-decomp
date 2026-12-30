#ifndef CLEAN_VCS_ALLOCATOR_HPP
#define CLEAN_VCS_ALLOCATOR_HPP
namespace clean_heap {
typedef unsigned U;
typedef unsigned char Byte;
enum { Available=0x80000000u,Next=0x40000000u,Previous=0x20000000u,Span=0x0fffffffu };
struct Block {
    U size,flags;
    struct Links { Block *left,*right,**owner; } links;
    Block* previous(){return reinterpret_cast<Block*>(reinterpret_cast<Byte*>(this)-(flags&Span));}
    Block* following(){return reinterpret_cast<Block*>(reinterpret_cast<Byte*>(this)+size);}
    bool available(){return (flags&Available)!=0;}
    bool afterFree(){return (flags&Next)!=0;}
    bool beforeFree(){return (flags&Previous)!=0;}
    U length(){return size;}
};
struct Pool { U stride; void* first; U committed; };
struct Heap;
typedef void* (*Fallback)(Heap*,U);
struct Heap {
    U capacity;
    Fallback reclaim;
    Block* root;
    Byte* first;
    Block* terminal;
    U used;
    bool clear;
    Byte* top;
    Byte* returned;
    Pool* pools[64];
    U ownerBytes;
    Pool** owner;
};
typedef char layout[sizeof(Block)==20 && sizeof(Heap)==300 ? 1 : -1];
// PSP layout offset of the user payload when this node is removed.
#define PAYLOAD_OFFSET ((U)&((Block*)0)->links)
extern "C" {
Block* rightmostBlock(Block*);
Block* searchSpan(Block*,U);
void insertSpan(Block*,Block**);
void detachSpan(Block*);
U unchargedSpace(Heap*);
U largestSpace(Heap*);
void setFallback(Heap*,Fallback);
Block* startRegion(Byte*,U,Block**);
Byte* trimTail(Heap*,U);
Byte* allocatePages(Heap*,U,Pool*);
void primePool(Heap*,U,U);
void* allocateBlock(Heap*,U);
void* allocateAlignedBlock(Heap*,U,U);
void joinRight(Block*);
void* allocateSpan(Block*,U,Block**);
void* defaultReclaim(Heap*,U);
void* allocateAlignedSpan(Block*,U,U,Block**);
void chainPages(Pool*,Byte*,U);
void splitAllocation(Block*,U,Block**);
void* reserveObject(U);
void* trimImage(Heap*,void*,U,int);
void releaseSpan(Block*,Block**);
void spanMarker(Block*,U);
void* fillBytes(void*,int,U);
extern Heap mainHeap;
void clearRegion(Heap*);
void initPartition(Heap*,Byte*,U,U);
void initMain(Byte*,U);
}
}
#endif
