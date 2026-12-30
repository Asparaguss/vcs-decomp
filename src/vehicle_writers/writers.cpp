#include "../script_memory/packet.hpp"
#include "../hinges/vehicle_parts.hpp"
namespace clean_vehicle {
// These views describe only the fields reached by the callbacks.
// The shorter variants expose only the common 0x220-byte prefix to base routines.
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
struct CoupledMotion {
    State hinges;
    Joint joint;
    float amount;
};

typedef char validStreamFields[sizeof(Joint)==24 && sizeof(State)==0x2f0 && sizeof(ExtendedMotion)==0x310 &&
    sizeof(ExtraMotion)==0x22c && sizeof(MotionSwitch)==0x22c && sizeof(CoupledMotion)==0x30c ? 1 : -1];


using clean_channels::Packet;
using clean_channels::putByte;
using clean_channels::putWord;
using clean_channels::putLong;
// Preserve raw float payloads in the SNC ABI without promoting the field.
static inline void writeScalar(Packet* out,float value){
    putLong(out,*reinterpret_cast<const Word*>(&value));
}

// The mask records are populated by the comparison pass. A full update
// initializes every byte to 255 instead. The nested masks have their own
// native offsets even when a callback selects only a byte of the mask.
struct VehicleMask { Word fields,detail[6]; };
struct HingeMask { Word fields; VehicleMask base; };
struct ExtendedMask { Word fields; HingeMask base; };
struct ExtraMask { Word fields; VehicleMask base; };
struct OptionalMask { Byte fields,pad[3]; VehicleMask base; };
struct SwitchMask { VehicleMask base; Word fields; };
struct CoupledMask { Word fields,joint; HingeMask base; };

typedef char validMasks[sizeof(VehicleMask)==28 && sizeof(HingeMask)==32 &&
    sizeof(ExtendedMask)==36 && sizeof(ExtraMask)==32 && sizeof(OptionalMask)==32 &&
    sizeof(SwitchMask)==32 && sizeof(CoupledMask)==40?1:-1];

extern "C" {
void writeVehicleBase(void*,Packet*,const State*,const VehicleMask*);
void writeHingeMotion(void*,Packet*,const State*,const HingeMask*);
}

// The caller supplies enough disjoint storage to append the selected fields.
// Packet::used is an unaligned 16-bit byte offset, counting its own header.
// The byte projections below refer to live, aligned fields of the input.

static inline float motionValue(const ExtendedMotion* in,Word index){
    return *reinterpret_cast<const float*>(reinterpret_cast<const Byte*>(in)+sizeof(State)+sizeof(float)*index);
}

// Pair indices two through four start at joint +8.
static inline void writeTailPair(Packet* out,const Joint* in,Word index){
    const Byte* later=reinterpret_cast<const Byte*>(in)+8;
    putByte(out,later[index*2]);
    putByte(out,later[index*2+1]);
}
static inline void writeSwitch(Packet* out,const MotionSwitch* in,Word index){
    const Byte* tail=reinterpret_cast<const Byte*>(in)+sizeof(in->base)+sizeof(float)*2;
    putByte(out,tail[index]);
}

extern "C" void writeMotionJoint(void*,Packet* out,const Joint* in,Word mask){
    putByte(out,Byte(mask));
    if(mask&1)writeScalar(out,in->angle);
    if(mask&2){
        putByte(out,in->pair[0][0]);
        putByte(out,in->pair[0][1]);
    }
    if(mask&4){
        putByte(out,in->pair[1][0]);
        putByte(out,in->pair[1][1]);
    }
    if(mask&8)writeTailPair(out,in,0);
    if(mask&16)writeTailPair(out,in,1);
    if(mask&32)writeTailPair(out,in,2);
    if(mask&64)putLong(out,in->first);
    if(mask&128)putLong(out,in->second);
}

extern "C" void writeExtendedMotion(void* self,Packet* out,const ExtendedMotion* in,const ExtendedMask* masks){
    Word fields=masks->fields;
    putLong(out,fields);
    if(fields&1)writeHingeMotion(self,out,&in->hinges,&masks->base);
    if(fields&2)writeScalar(out,motionValue(in,0));
    if(fields&4)writeScalar(out,motionValue(in,1));
    if(fields&8)writeScalar(out,motionValue(in,2));
    if(fields&16)writeScalar(out,motionValue(in,3));
    if(fields&32)writeScalar(out,motionValue(in,4));
    if(fields&64)writeScalar(out,motionValue(in,5));
    if(fields&128)writeScalar(out,motionValue(in,6));
    if(fields&256)writeScalar(out,motionValue(in,7));
}

extern "C" void writeExtraMotion(void* self,Packet* out,const ExtraMotion* in,const ExtraMask* masks){
    Word fields=masks->fields;
    putLong(out,fields);
    if(fields&1)writeVehicleBase(self,out,reinterpret_cast<const State*>(in),&masks->base);
    if(fields&2)writeScalar(out,in->first);
    if(fields&4)writeScalar(out,in->second);
    if(fields&8)writeScalar(out,in->third);
}

extern "C" void writeOptionalMotion(void* self,Packet* out,const State* in,const OptionalMask* masks){
    Word fields=masks->fields;
    putLong(out,fields);
    if(fields&1)writeVehicleBase(self,out,in,&masks->base);
}

extern "C" void writeOptionalHinges(void* self,Packet* out,const State* in,const ExtendedMask* masks){
    Word fields=masks->fields;
    putLong(out,fields);
    if(fields&1)writeHingeMotion(self,out,in,&masks->base);
}

extern "C" void writeCoupledMotion(void* self,Packet* out,const CoupledMotion* in,const CoupledMask* masks){
    Word fields=masks->fields;
    putLong(out,fields);
    if(fields&8192)writeHingeMotion(self,out,&in->hinges,&masks->base);
    if(fields&1)writeMotionJoint(self,out,&in->joint,masks->joint);
    if(fields&16384)writeScalar(out,in->amount);
}

extern "C" void writeSwitchedMotion(void* self,Packet* out,const MotionSwitch* in,const SwitchMask* masks){
    Half fields=Half(masks->fields);
    putWord(out,fields);
    if(fields&1)writeVehicleBase(self,out,reinterpret_cast<const State*>(in),&masks->base);
    if(fields&2)writeScalar(out,in->first);
    if(fields&4)writeSwitch(out,in,0);
    if(fields&8)writeSwitch(out,in,1);
    if(fields&16)writeScalar(out,in->second);
}
}
