#include "../hinges/vehicle_parts.hpp"
namespace clean_vehicle {
struct TimedFields;
extern "C" void readTimedFields(void*,Reader*,TimedFields*);
extern "C" void readVehiclePosition(void*,Reader*,State*);
extern "C" void readVehiclePart(void*,Reader*,State*,int);
// The signed adjustment is applied before the owner callback at table offset 0x30.
struct SelectEntry { short adjust; Half pad; void (*set)(void*,short); };
struct Selection { Byte prefix[0x5c]; SelectEntry* methods; };
struct Recipient {
    Byte prefix[0x70];
    Selection* object;
    Byte pad[16],a,b,c,unused,d,e,f;
};
// Only the 0x214-byte common prefix is visible to this reader.
// The bit fields use the pinned low-to-high SNC allocation at offset 0xcc.
struct VehicleInput {
    Byte prefix[0xb0],code,gap[3];
    float x,y,z;
    Byte high,status,tag,low,options,space[3];
    float amount;
    unsigned char f0:1,f1:1,f2:1,f3:1,rest:4;
    signed char detail,first,second,active;
    Byte middle[0xef];
    Byte part,more[7];
    float scale,weight;
    signed char kind;
    Byte pad[3],timed[56],index,tail[3];
    Word value;
};
typedef char validInput[sizeof(VehicleInput)==0x214 && sizeof(Recipient)==0x8c && sizeof(SelectEntry)==8 ? 1 : -1];
static inline Half readHalf(const volatile Byte*& p){
    unsigned lo=*p++;
    unsigned hi=*p++;
    return Half(lo | (hi<<8));
}
static inline Word readLong(const volatile Byte*& p){
    Word lo=readHalf(p);
    Word hi=readHalf(p);
    return lo|(hi<<16);
}
static inline float readFloat(const volatile Byte*& p){
    // Same 32-bit SNC payload view as the common motion reader.
    Word bits=readLong(p);
    return *reinterpret_cast<const float*>(&bits);
}


extern "C" void readVehicleBase(void* self,Reader* input,State* state){
    State* dest=state;
    const volatile Byte*& p=input->current;
    Word fields=readLong(p);
    if(fields&8192)readVehiclePosition(self,input,dest);
    if(fields&32768)readTimedFields(self,input,reinterpret_cast<TimedFields*>(dest->prefix+0x1d4));
    int i=0;
    for(;i<4;++i){
        if(fields&(128<<i))readVehiclePart(self,input,dest,i);
    }
    VehicleInput* out=reinterpret_cast<VehicleInput*>(dest);
    if(fields&2048)out->part=*p++;
    if(fields&1)out->x=readFloat(p);
    if(fields&2)out->y=readFloat(p);
    if(fields&4)out->z=readFloat(p);
    if(fields&8){
        Byte v=*p++;
        out->low=v&127;
        out->high=(v&128)!=0;
    }
    if(fields&0x100000)out->code=*p++;
    if(fields&16)out->tag=*p++;
    if(fields&32)out->amount=readFloat(p);
    if(fields&64){
        Half v=readHalf(p);
        out->options=v&63;
        out->f0=(v&64)!=0;
        out->f1=(v&128)!=0;
        out->status=(v&256)!=0;
        out->f2=(v&512)!=0;
        out->f3=(v&1024)!=0;
    }
    if(fields&65536){
        out->first=*p++;
        // A negative selection leaves the prior active slot intact.
        signed char first=out->first;
        if(first>=0)out->active=first;
    }
    if(fields&16384)out->scale=readFloat(p);
    if(fields&0x20000)out->second=*p++;
    if(fields&4096){
        Recipient* target=static_cast<Recipient*>(self);
        Selection* object=target->object;
        const SelectEntry* entry=&object->methods[6];
        entry->set(reinterpret_cast<Byte*>(object)+entry->adjust,short(readHalf(p)));
        target->a=*p++;
        target->b=*p++;
        target->c=*p++;
        target->d=*p++;
        target->e=*p++;
        target->f=*p++;
    }
    if(fields&0x40000)out->detail=*p++;
    if(fields&0x80000){
        out->weight=readFloat(p);
        out->kind=*p++;
    }
    if(fields&0x200000)out->index=*p++;
    if(fields&0x400000)out->value=readLong(p);
}
}
