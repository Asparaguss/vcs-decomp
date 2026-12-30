#include "../script_memory/packet.hpp"
#include "../hinges/vehicle_parts.hpp"
namespace clean_vehicle {
using clean_channels::Packet;
using clean_channels::putByte;
using clean_channels::putWord;
using clean_channels::putLong;
// Writer masks share the published seven-word comparison layout.
struct VehicleMask { Word fields,detail[6]; };
struct HingeMask { Word fields; VehicleMask base; };
struct TimedOutput;
// Aligned, read-only SNC view of the same seven Word slots. The last
// four are grouped as part selections at bytes 12 through 27.
struct MaskView { Word fields,position,timed,parts[4]; };
typedef char validMasksBase[sizeof(VehicleMask)==28 && sizeof(MaskView)==28 && sizeof(HingeMask)==32 ? 1 : -1];
// Aligned SNC field view over the common prefix. This never requires the
// trailing hinge state from a shorter vehicle record.
struct VehicleFields {
    Byte prefix[0xb0],code,gap[3];
    float x,y,z;
    Byte high,status,tag,low,options,space[3];
    float amount;
    signed char flags,detail,first,second;
    Byte middle[0xf0];
    Byte part,more[7];
    float scale,weight;
    signed char kind;
    Byte pad[3],timed[56],index,tail[3];
    Word value;
};
struct VehicleOwner {
    Byte prefix[0x70];
    Entity* object;
    Byte pad[16],a,b,c,unused,d,e,f;
};
typedef char validOutput[sizeof(VehicleFields)==0x214 && sizeof(VehicleOwner)==0x8c ? 1 : -1];
extern "C" void writeVehiclePosition(void*,Packet*,const State*,Word);
extern "C" void writeTimedFields(void*,Packet*,const TimedOutput*,unsigned);
extern "C" void writeVehiclePart(void*,Packet*,const State*,int,Word);
// Preserve the raw bits of the PSP float in the wire representation.
static inline void number(Packet* out,float value){
    putLong(out,*reinterpret_cast<const Word*>(&value));
}
static inline void small(Packet* out,signed char value){
    putByte(out,Byte(value));
}
using clean_channels::Vec3;
extern "C" void writeVec3(Packet*,const Vec3*);
struct PositionObject {
    Byte prefix[0xc0];
    Vec3 point;
    Word pad;
    float x,y,z,rx,ry;
    Byte tail[0x74];
    float scalar;
};
static inline const PositionObject* positionObject(const void* self){
    return reinterpret_cast<const PositionObject*>(static_cast<const VehicleOwner*>(self)->object);
}
typedef char validPosition[sizeof(PositionObject)==0x15c ? 1 : -1];
extern "C" void writeVehiclePosition(void* self,Packet* out,const State* state,Word fields){
    putByte(out,Byte(fields));
    if(fields&1){
        writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x10));
        writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x20));
        writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x30));
    }
    if(fields&2)writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x40));
    if(fields&4)writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x60));
    if(fields&8)writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x70));
    if(fields&16)writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x80));
    if(fields&32)writeVec3(out,reinterpret_cast<const Vec3*>(state->prefix+0x90));
    if(fields&64){
        number(out,positionObject(self)->x);
        number(out,positionObject(self)->y);
        number(out,positionObject(self)->z);
        number(out,positionObject(self)->rx);
        number(out,positionObject(self)->ry);
        number(out,positionObject(self)->scalar);
        writeVec3(out,&positionObject(self)->point);
    }
    if(fields&128)putByte(out,state->prefix[0xa0]);
}

extern "C" void writeVehicleBase(void* self,Packet* out,const State* state,const VehicleMask* mask){

    Word fields=mask->fields;
    putLong(out,fields);
    if(fields&8192)writeVehiclePosition(self,out,state,reinterpret_cast<const MaskView*>(mask)->position);
    if(fields&32768)writeTimedFields(self,out,reinterpret_cast<const TimedOutput*>(state->prefix+0x1d4),reinterpret_cast<const MaskView*>(mask)->timed);
    int i=0;
    for(;i<4;++i){
        if(fields&(128<<i))writeVehiclePart(self,out,state,i,reinterpret_cast<const MaskView*>(mask)->parts[i]);
    }
    const VehicleFields* in=reinterpret_cast<const VehicleFields*>(state);
    if(fields&2048)putByte(out,in->part);
    if(fields&1)number(out,in->x);
    if(fields&2)number(out,in->y);
    if(fields&4)number(out,in->z);
    if(fields&8)putByte(out,Byte(in->low|(in->high?128:0)));
    if(fields&(1<<20))putByte(out,in->code);
    if(fields&16)putByte(out,in->tag);
    if(fields&32)number(out,in->amount);
    if(fields&64){
        Word bits=in->options;
        bits|=((in->flags&8)?1024:0)|((in->flags&4)?512:0);
        bits|=(in->status?256:0)|((in->flags&2)?128:0);
        bits|=(in->flags&1)?64:0;
        putWord(out,Half(bits));
    }
    if(fields&(1<<16))small(out,in->first);
    if(fields&16384)number(out,in->scale);
    if(fields&(1<<17))small(out,in->second);
    if(fields&4096){
        putWord(out,Half(static_cast<const VehicleOwner*>(self)->object->id));
        putByte(out,static_cast<const VehicleOwner*>(self)->a);
        putByte(out,static_cast<const VehicleOwner*>(self)->b);
        putByte(out,static_cast<const VehicleOwner*>(self)->c);
        putByte(out,static_cast<const VehicleOwner*>(self)->d);
        putByte(out,static_cast<const VehicleOwner*>(self)->e);
        putByte(out,static_cast<const VehicleOwner*>(self)->f);
    }
    if(fields&(1<<18))small(out,in->detail);
    if(fields&(1<<19)){
        number(out,in->weight);
        small(out,in->kind);
    }
    if(fields&(1<<21))putByte(out,in->index);
    if(fields&(1<<22))putLong(out,in->value);
}
}
