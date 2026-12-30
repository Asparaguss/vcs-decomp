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
Word compareMotionJoint(void*,const Joint*,const Joint*);
void writeChangedHinges(void*,Packet*,const State*,const ExtendedMask*);
void* fillBytes(void*,int,Word);
void compareVehicleBase(void*,State*,const State*,int,VehicleMask*);
void compareHingeMotion(void*,State*,const State*,int,HingeMask*);
}

// Preserve the original open lower edge and closed upper edge in float precision.
static inline bool nearMotion(float a,float b){
    float delta=a-b;
    return delta>-0.000001f && delta<=0.000001f;
}
extern "C" void writeExtendedMotion(void* self,Packet* out,const ExtendedMotion* in,const ExtendedMask* masks);
extern "C" void writeExtraMotion(void* self,Packet* out,const ExtraMotion* in,const ExtraMask* masks);
extern "C" void writeOptionalMotion(void* self,Packet* out,const State* in,const OptionalMask* masks);
extern "C" void writeOptionalHinges(void* self,Packet* out,const State* in,const ExtendedMask* masks);
extern "C" void writeCoupledMotion(void* self,Packet* out,const CoupledMotion* in,const CoupledMask* masks);
extern "C" void writeSwitchedMotion(void* self,Packet* out,const MotionSwitch* in,const SwitchMask* masks);

// Project a live element of value[] with the byte offset used by the writer.
static inline float motionValue(const ExtendedMotion* in,Word index){
    return *reinterpret_cast<const float*>(reinterpret_cast<const Byte*>(in)+sizeof(State)+sizeof(float)*index);
}


// Sender entry points receive disjoint live records and enough packed output space.
// Comparison masks accumulate selections in place. The gap lane is forwarded unchanged.
// Only the common 0x220-byte prefix is exposed by the shorter records to base services.
extern "C" void compareExtendedMotion(void* self,ExtendedMotion* current,const ExtendedMotion* previous,int gap,ExtendedMask* masks){
    Word& fields=masks->fields;
    compareHingeMotion(self,&current->hinges,&previous->hinges,gap,&masks->base);
    if(masks->base.fields || masks->base.base.fields)fields|=1;
    if(!nearMotion(motionValue(previous,0),motionValue(current,0)))fields|=2;
    if(!nearMotion(motionValue(previous,1),motionValue(current,1)))fields|=4;
    if(!nearMotion(motionValue(previous,2),motionValue(current,2)))fields|=8;
    if(!nearMotion(motionValue(previous,3),motionValue(current,3)))fields|=16;
    if(!nearMotion(motionValue(previous,4),motionValue(current,4)))fields|=32;
    if(!nearMotion(motionValue(previous,5),motionValue(current,5)))fields|=64;
    if(!nearMotion(motionValue(previous,6),motionValue(current,6)))fields|=128;
    if(!nearMotion(motionValue(previous,7),motionValue(current,7)))fields|=256;
}

extern "C" int sendExtendedMotion(void* self,Packet* out,ExtendedMotion* current,const ExtendedMotion* previous,int gap){
    ExtendedMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareExtendedMotion(self,current,previous,gap,&masks);
    writeExtendedMotion(self,out,current,&masks);
    return 1;
}

extern "C" void compareExtraMotion(void* self,ExtraMotion* current,const ExtraMotion* previous,int gap,ExtraMask* masks){
    Word& fields=masks->fields;
    compareVehicleBase(self,reinterpret_cast<State*>(current),reinterpret_cast<const State*>(previous),gap,&masks->base);
    if(masks->base.fields)fields|=1;
    if(!nearMotion(previous->first,current->first))fields|=2;
    if(!nearMotion(previous->second,current->second))fields|=4;
    if(!nearMotion(previous->third,current->third))fields|=8;
}

extern "C" int sendExtraMotion(void* self,Packet* out,ExtraMotion* current,const ExtraMotion* previous,int gap){
    ExtraMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareExtraMotion(self,current,previous,gap,&masks);
    writeExtraMotion(self,out,current,&masks);
    return 1;
}

extern "C" void compareOptionalMotion(void* self,State* current,const State* previous,int gap,OptionalMask* masks){
    compareVehicleBase(self,current,previous,gap,&masks->base);
    if(masks->base.fields)masks->fields|=1;
}

extern "C" int sendOptionalMotion(void* self,Packet* out,State* current,const State* previous,int gap){
    OptionalMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareOptionalMotion(self,current,previous,gap,&masks);
    writeOptionalMotion(self,out,current,&masks);
    return 1;
}

extern "C" void compareOptionalHinges(void* self,State* current,const State* previous,int gap,ExtendedMask* masks){
    Word& fields=masks->fields;
    compareHingeMotion(self,current,previous,gap,&masks->base);
    fields|=1;
}

extern "C" int sendOptionalHinges(void* self,Packet* out,State* current,const State* previous,int gap){
    ExtendedMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareOptionalHinges(self,current,previous,gap,&masks);
    writeOptionalHinges(self,out,current,&masks);
    return 1;
}

extern "C" void compareCoupledMotion(void* self,CoupledMotion* current,const CoupledMotion* previous,int gap,CoupledMask* masks){
    Word& fields=masks->fields;
    compareHingeMotion(self,&current->hinges,&previous->hinges,gap,&masks->base);
    if(masks->base.fields)fields|=8192;
    masks->joint=compareMotionJoint(self,&current->joint,&previous->joint);
    if(masks->joint)fields|=1;
    if(!nearMotion(previous->amount,current->amount))fields|=16384;
}

extern "C" int sendCoupledMotion(void* self,Packet* out,CoupledMotion* current,const CoupledMotion* previous,int gap){
    CoupledMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareCoupledMotion(self,current,previous,gap,&masks);
    if(masks.fields){
        writeCoupledMotion(self,out,current,&masks);
        return 1;
    }
    return 0;
}

extern "C" void compareChangedHinges(void* self,State* current,const State* previous,int gap,ExtendedMask* masks){
    Word& fields=masks->fields;
    compareHingeMotion(self,current,previous,gap,&masks->base);
    if(masks->base.fields || masks->base.base.fields)fields|=1;
}

extern "C" int sendChangedHinges(void* self,Packet* out,State* current,const State* previous,int gap){
    ExtendedMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareChangedHinges(self,current,previous,gap,&masks);
    writeChangedHinges(self,out,current,&masks);
    return 1;
}

extern "C" void compareSwitchedMotion(void* self,MotionSwitch* current,const MotionSwitch* previous,int gap,SwitchMask* masks);

extern "C" int sendSwitchedMotion(void* self,Packet* out,MotionSwitch* current,const MotionSwitch* previous,int gap){
    SwitchMask masks;
    fillBytes(&masks,0,sizeof(masks));
    compareSwitchedMotion(self,current,previous,gap,&masks);
    if(masks.fields){
        writeSwitchedMotion(self,out,current,&masks);
        return 1;
    }
    return 0;
}
}
