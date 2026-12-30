// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
void discardEntry_08b65c24(Pool*,Byte*);
extern Pool* pool_08badef0;

void releasePoolEntry_08b65c24(Pool* pool,Byte* object){
    int i=int(object-pool->data)/12;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void returnToPool_08807cb8(Byte* object){
    discardEntry_08b65c24(pool_08badef0,object);
}
}
