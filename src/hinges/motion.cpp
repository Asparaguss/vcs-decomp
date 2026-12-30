#include "vehicle_parts.hpp"
namespace clean_vehicle {
inline Half half(const volatile Byte*& p) {
    unsigned lo=*p++;
    unsigned hi=*p++;
    return Half(lo | (hi<<8));
}
inline Word word(const volatile Byte*& p) {
    Word lo=half(p);
    Word hi=half(p);
    return lo|(hi<<16);
}
inline float scalar(const volatile Byte*& p) {
    // SNC's 32-bit type reinterpretation preserves the saved float bits.
    Word u=word(p);
    return *reinterpret_cast<float*>(&u);
}

// 08aad1e0. Bit zero delegates to the base reader. Bit 13 restores a halfword.
// Bits 1..6 and 7..12 select the angle and speed fields in six 32-byte rows.
// The input cursor and destination use 32-bit guest addresses.
extern "C" void readHingeMotion(void* self,Reader* input,State* vehicle) {
    const volatile Byte*& p=input->current;
    Word flags=word(p);
    State* current=vehicle;
    if(flags&1)readVehicleBase(self,input,vehicle);
    if(flags&0x2000)current->changed=half(p);
    int i=0,angleMask=2,speedMask=128;
    State* data=current;
    Word angle=Word(&data->part[0].angle);
    Word speed=Word(&data->part[0].speed);
    for(;i<6;++i,angle+=sizeof(Motion),speed+=sizeof(Motion)) {
        if(flags&(angleMask<<i))*reinterpret_cast<float*>(angle)=scalar(p);
        if(flags&(speedMask<<i))*reinterpret_cast<float*>(speed)=scalar(p);
    }
}
}
