#include "pool.hpp"
// Handle values contain the slot index in the high bits and the current
// status byte in the low bits. The caller supplies pointers from this pool.
typedef unsigned U;
typedef unsigned char Byte;
extern "C" {
int makePedHandle(ObjectPool* pool,Byte* ptr){
    int index=(ptr-pool->data)/3344;
    if(U(index)<U(pool->count))return (index<<8)+pool->status[index];
    return -1;
}

U* resolveHandle_08b65c68(ObjectPool* pool,int handle){
    int index=handle>>8;
    if(index<0 || index>=pool->count)return 0;
    if(pool->status[index]==(handle&255))
        return reinterpret_cast<U*>(pool->data+index*3344);
    return 0;
}

int handleOfPed(Byte* obj){ return makePedHandle(objectPool_08badef8,obj); }
U* findPedByHandle(int handle){ return resolveHandle_08b65c68(objectPool_08badef8,handle); }

int makeVehicleHandle(ObjectPool* pool,Byte* ptr){
    int index=(ptr-pool->data)/2080;
    if(U(index)<U(pool->count))return (index<<8)+pool->status[index];
    return -1;
}

U* resolveHandle_08b65cc4(ObjectPool* pool,int handle){
    int index=handle>>8;
    if(index<0 || index>=pool->count)return 0;
    if(pool->status[index]==(handle&255))
        return reinterpret_cast<U*>(pool->data+index*2080);
    return 0;
}

int handleOfVehicle(Byte* obj){ return makeVehicleHandle(objectPool_08badefc,obj); }
U* findVehicleByHandle(int handle){ return resolveHandle_08b65cc4(objectPool_08badefc,handle); }

int makeObjectHandle(ObjectPool* pool,Byte* ptr){
    int index=(ptr-pool->data)/544;
    if(U(index)<U(pool->count))return (index<<8)+pool->status[index];
    return -1;
}

U* resolveHandle_08b65d28(ObjectPool* pool,int handle){
    int index=handle>>8;
    if(index<0 || index>=pool->count)return 0;
    if(pool->status[index]==(handle&255))
        return reinterpret_cast<U*>(pool->data+index*544);
    return 0;
}

int handleOfObject(Byte* obj){ return makeObjectHandle(objectPool_08badf08,obj); }
U* findObjectByHandle(int handle){ return resolveHandle_08b65d28(objectPool_08badf08,handle); }
}
