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
void discardEntry_08b66938(Pool*,Byte*);
void discardEntry_08b66d30(Pool*,Byte*);
void discardEntry_08b67490(Pool*,Byte*);
void discardEntry_08b6a848(Pool*,Byte*);
void discardEntry_08b6cee4(Pool*,Byte*);
void discardEntry_08b6d9d0(Pool*,Byte*);
void discardEntry_08b6da6c(Pool*,Byte*);
void discardEntry_08b727a8(Pool*,Byte*);
extern Pool* pool_08badef4;
extern Pool* pool_08badef8;
extern Pool* pool_08badefc;
extern Pool* pool_08badf00;
extern Pool* pool_08badf04;
extern Pool* pool_08badf08;
extern Pool* pool_08badf0c;
extern Pool* pool_08badf14;

void releasePoolEntry_08b66938(Pool* pool,Byte* object){
    int i=int(object-pool->data)/544;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b66d30(Pool* pool,Byte* object){
    int i=int(object-pool->data)/48;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b67490(Pool* pool,Byte* object){
    int i=int(object-pool->data)/352;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b6a848(Pool* pool,Byte* object){
    int i=int(object-pool->data)/3344;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b6cee4(Pool* pool,Byte* object){
    int i=int(object-pool->data)/20;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b6d9d0(Pool* pool,Byte* object){
    int i=int(object-pool->data)/96;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b6da6c(Pool* pool,Byte* object){
    int i=int(object-pool->data)/96;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b70918(Pool* pool,Byte* object){
    int i=int(object-pool->data)/28;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b70a34(Pool* pool,Byte* object){
    int i=int(object-pool->data)/96;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void releasePoolEntry_08b727a8(Pool* pool,Byte* object){
    int i=int(object-pool->data)/2080;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}

void returnToPool_0882b9cc(Byte* object){
    discardEntry_08b66938(pool_08badf08,object);
}

void returnToPool_0884c71c(Byte* object){
    discardEntry_08b66d30(pool_08badf14,object);
}

void returnToPool_0887f0e4(Byte* object){
    discardEntry_08b67490(pool_08badf0c,object);
}

void returnToPool_08906308(Byte* object){
    discardEntry_08b6a848(pool_08badef8,object);
}

void returnToPool_0897ebf4(Byte* object){
    discardEntry_08b6cee4(pool_08badef4,object);
}

void returnToPool_08a1963c(Byte* object){
    discardEntry_08b6d9d0(pool_08badf04,object);
}

void returnToPool_08a3cc04(Byte* object){
    discardEntry_08b6da6c(pool_08badf00,object);
}

void returnToPool_08aff2e0(Byte* object){
    discardEntry_08b727a8(pool_08badefc,object);
}
}
