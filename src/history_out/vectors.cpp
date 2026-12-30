#include "../packet_fields/record.hpp"
namespace clean_channels {
// Only the first three floats of each 16-byte vector are serialized.
struct AlignedTriple { Vec3 value; unsigned extra; };
struct AxisRecord {
    Byte base[16];
    Vec3 point;
    Byte gap[4],kind,pad[15];
    AlignedTriple vectors[3];
    float scale;
    Word index;
    Byte flags;
};
struct PointRecord {
    Byte base[16];
    unsigned first,tag,second;
    Byte gap[4];
    AlignedTriple point;
    Byte mode;
    float amount;
    Byte flags,kind,pad[2],extra;
};
typedef char validLayout[sizeof(AxisRecord)==104 && sizeof(PointRecord)==64 ? 1 : -1];
// Same raw 32-bit float view as the vehicle writers on the SNC target.
static inline void scalar(Packet* out,float value){
    putLong(out,*reinterpret_cast<const unsigned*>(&value));
}
extern "C" {
void writeVec3(Packet*,const Vec3*);
void writeAxisRecord(History*,Packet* out,const AxisRecord* data,unsigned fields){
    putWord(out,Word(fields));
    if(fields&1)scalar(out,data->point.x);
    if(fields&2)scalar(out,data->point.y);
    if(fields&4)scalar(out,data->point.z);
    if(fields&8)putByte(out,data->kind);
    // Dispatch order is second, first, third. Use the fixed byte offsets
    // of the aligned vector subobjects to preserve the original addends.
    if(fields&32)writeVec3(out,reinterpret_cast<const Vec3*>(reinterpret_cast<const Byte*>(data)+64));
    if(fields&16)writeVec3(out,reinterpret_cast<const Vec3*>(reinterpret_cast<const Byte*>(data)+48));
    if(fields&64)writeVec3(out,reinterpret_cast<const Vec3*>(reinterpret_cast<const Byte*>(data)+80));
    if(fields&128)scalar(out,data->scale);
    if(fields&256)putByte(out,data->flags);
    if(fields&512)putWord(out,data->index);
}

void writePointRecord(History*,Packet* out,const PointRecord* data,unsigned fields){
    putByte(out,Byte(fields));
    // The mode byte is unconditional. The tag is narrowed on output.
    const Byte* mode=&data->mode;
    putByte(out,*mode);
    if(fields&1){
        putLong(out,data->first);
        putByte(out,Byte(data->tag));
        putLong(out,data->second);
        writeVec3(out,&data->point.value);
        putByte(out,data->flags);
        putByte(out,data->kind);
    }
    if(fields&2)scalar(out,data->amount);
    if(fields&4)putByte(out,data->extra);
}
}
}
