#include "../hinges/vehicle_parts.hpp"
namespace clean_vehicle {
extern "C" void readHingeMotion(void*,Reader*,State*);
// These views describe only the fields reached by the callbacks.
// The two shorter variants pass the common 0x220-byte prefix to the
// external base reader. They never access hinge rows through that view.
struct ExtendedMotion {
    State hinges;
    float value[8];
};
struct ExtraMotion {
    Byte base[0x220];
    float first,second,third;
};
struct MotionSwitch {
    Byte base[0x220];
    float first,second;
    Byte switchA,switchB;
};
struct Joint {
    float angle;
    Byte pair[5][2];
    Byte pad[2];
    Word first,second;
};
extern "C" void readMotionJoint(void*,Reader*,Joint*);
struct CoupledMotion {
    State hinges;
    Joint joint;
    float amount;
};

typedef char validStreamFields[sizeof(Joint)==24 && sizeof(State)==0x2f0 && sizeof(ExtendedMotion)==0x310 &&
    sizeof(ExtraMotion)==0x22c && sizeof(MotionSwitch)==0x22c && sizeof(CoupledMotion)==0x30c ? 1 : -1];

// Read the packet in little-endian order and preserve the float payload
// using the same SNC word view as the common hinge reader.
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
    Word bits=readLong(p);
    return *reinterpret_cast<float*>(&bits);
}

extern "C" void readExtendedMotion(void* self,Reader* input,ExtendedMotion* output){
    ExtendedMotion* dest=output;
    const volatile Byte*& p=input->current;
    Word mask=readLong(p);
    if(mask&1)readHingeMotion(self,input,&dest->hinges);
    if(mask&2)dest->value[0]=readFloat(p);
    if(mask&4)dest->value[1]=readFloat(p);
    if(mask&8)dest->value[2]=readFloat(p);
    if(mask&16)dest->value[3]=readFloat(p);
    if(mask&32)dest->value[4]=readFloat(p);
    if(mask&64)dest->value[5]=readFloat(p);
    if(mask&128)dest->value[6]=readFloat(p);
    if(mask&256)dest->value[7]=readFloat(p);
}

extern "C" void readExtraMotion(void* self,Reader* input,ExtraMotion* output){
    ExtraMotion* dest=output;
    const volatile Byte*& p=input->current;
    Word mask=readLong(p);
    if(mask&1)readVehicleBase(self,input,reinterpret_cast<State*>(dest));
    if(mask&2)dest->first=readFloat(p);
    if(mask&4)dest->second=readFloat(p);
    if(mask&8)dest->third=readFloat(p);
}

extern "C" void readOptionalMotion(void* self,Reader* input,State* output){
    State* dest=output;
    const volatile Byte*& p=input->current;
    Word mask=readLong(p);
    if(mask&1)readVehicleBase(self,input,dest);
}

extern "C" void readOptionalHinges(void* self,Reader* input,State* output){
    State* dest=output;
    const volatile Byte*& p=input->current;
    Word mask=readLong(p);
    if(mask&1)readHingeMotion(self,input,dest);
}

// This callback consumes an ordinary memory buffer. The original code
// can load the next cursor before reading the previously selected byte.
static inline Half ordinaryHalf(const Byte*& p){
    unsigned lo=*p++;
    unsigned hi=*p++;
    return Half(lo | (hi<<8));
}
static inline Word ordinaryLong(const Byte*& p){
    Word lo=ordinaryHalf(p);
    Word hi=ordinaryHalf(p);
    return lo|(hi<<16);
}
static inline float ordinaryFloat(const Byte*& p){
    Word bits=ordinaryLong(p);
    return *reinterpret_cast<float*>(&bits);
}

extern "C" void readSwitchedMotion(void* self,Reader* input,MotionSwitch* output){
    MotionSwitch* dest=output;
    const Byte*& p=const_cast<const Byte*&>(input->current);
    Half mask=ordinaryHalf(p);
    if(mask&1)readVehicleBase(self,input,reinterpret_cast<State*>(dest));
    if(mask&2)dest->first=ordinaryFloat(p);
    if(mask&4)dest->switchA=*p++;
    if(mask&8)dest->switchB=*p++;
    if(mask&16)dest->second=ordinaryFloat(p);
}

extern "C" void readCoupledMotion(void* self,Reader* input,CoupledMotion* output){
    CoupledMotion* dest=output;
    const volatile Byte*& p=input->current;
    Word mask=readLong(p);
    if(mask&8192)readHingeMotion(self,input,&dest->hinges);
    if(mask&1)readMotionJoint(self,input,&dest->joint);
    if(mask&16384)dest->amount=readFloat(p);
}

extern "C" void readMotionJoint(void*,Reader* input,Joint* dest){
    const volatile Byte*& p=input->current;
    Byte mask=*p++;
    if(mask&1)dest->angle=readFloat(p);
    if(mask&2){
        dest->pair[0][0]=*p++;
        dest->pair[0][1]=*p++;
    }
    if(mask&4){
        dest->pair[1][0]=*p++;
        dest->pair[1][1]=*p++;
    }
    if(mask&8){
        dest->pair[2][0]=*p++;
        dest->pair[2][1]=*p++;
    }
    if(mask&16){
        dest->pair[3][0]=*p++;
        dest->pair[3][1]=*p++;
    }
    if(mask&32){
        dest->pair[4][0]=*p++;
        dest->pair[4][1]=*p++;
    }
    if(mask&64)dest->first=readLong(p);
    if(mask&128)dest->second=readLong(p);
}
}
