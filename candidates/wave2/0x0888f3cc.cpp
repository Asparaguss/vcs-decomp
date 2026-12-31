#include "../../src/script_memory/packet.hpp"
#include "../../src/hinges/vehicle_parts.hpp"
namespace clean_vehicle {
using clean_channels::Vec3;
extern "C" void readVec3(Reader*,Vec3*);
struct Link {
    Byte pad[0x34];
    Half index;
};
struct Session {
    Byte pad[0x64];
    Link* link;
};
extern "C" Session storage_08bc8fc0;
struct PositionObject {
    Byte prefix[0x4c];
    Word flags;
    Byte mid[0xc0-0x50];
    Vec3 point;
    Word pad;
    float x,y,z,rx,ry;
    Byte tail[0x70];
    Byte mode;
    Byte pad2[3];
    float scalar;
};
typedef char validPosition[sizeof(PositionObject)==0x15c ? 1 : -1];
struct Owner {
    Byte prefix[0x70];
    PositionObject* object;
};
struct VehicleOwner {
    Byte prefix[3];
    signed char slot;
    Byte pad[100];
    PositionObject* local;
    Word gap;
    PositionObject* object;
};
typedef char validOwner[sizeof(VehicleOwner)==0x74 ? 1 : -1];
#define POS(v) reinterpret_cast<PositionObject*>(reinterpret_cast<Owner*>(v)->object)
__attribute__((weak)) static inline Half readHalf(const volatile Byte*& p){
    unsigned lo=*p++;
    unsigned hi=*p++;
    return Half(lo | (hi<<8));
}
__attribute__((weak)) static inline Word readLong(const volatile Byte*& p){
    Word lo=readHalf(p);
    Word hi=readHalf(p);
    return lo|(hi<<16);
}
__attribute__((weak)) static inline float readFloat(const volatile Byte*& p){
    Word bits=readLong(p);
    return *reinterpret_cast<const float*>(&bits);
}
typedef int Quad __attribute__((mode(V4SF)));
extern "C" void readVehiclePosition(void* data,Reader* input,State* state){
    const volatile Byte*& p=input->current;
    Byte fields=*p++;
    if(fields&1){
        readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x10));
        readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x20));
        readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x30));
    }
    if(fields&2)readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x40));
    if(fields&4){
        float tmp[6];
        readVec3(input,reinterpret_cast<Vec3*>(tmp));
        *reinterpret_cast<volatile Quad*>(state->prefix+0x60)=*reinterpret_cast<Quad*>(tmp);
    }
    if(fields&8)readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x70));
    if(fields&16)readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x80));
    if(fields&32)readVec3(input,reinterpret_cast<Vec3*>(state->prefix+0x90));
    VehicleOwner* self=static_cast<VehicleOwner*>(data);
    if(fields&64){
        float* d;
        d=&POS(self)->x; *d=readFloat(p);
        d=&POS(self)->y; *d=readFloat(p);
        d=&POS(self)->z; *d=readFloat(p);
        d=&POS(self)->rx; *d=readFloat(p);
        d=&POS(self)->ry; *d=readFloat(p);
        POS(self)->scalar=readFloat(p);
        readVec3(input,&POS(self)->point);
    }
    if(fields&128){
        Byte v=*p++;
        POS(self)->mode=v;
        Word* flags=&POS(self)->flags;
        *flags=(*flags&~0x00080000u)|((Word(v&0x20)&1u)<<19);
        bool same=(self->slot==storage_08bc8fc0.link->index) & 0xff;
        if(same)self->local->mode=v;
        state->prefix[0xa0]=v;
    }
}
}
