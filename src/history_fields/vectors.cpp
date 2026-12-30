#include "../packet_fields/record.hpp"
namespace clean_channels {
extern "C" {
void readCommon(History*,Stream*,Record*);
void readVec3(Stream*,Vec3*);
void readTextField(Stream*,Text*);
}
// Packet triples carry three floats. The fourth destination word is untouched.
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
struct LabelRecord {
    Byte common[32];
    Byte kind;
    float amount;
    Byte flags,mode;
    Text label;
};
typedef char validLayout[sizeof(AxisRecord)==104 && sizeof(PointRecord)==64 && sizeof(LabelRecord)==52 ? 1 : -1];
// Preserve 32-bit payloads using the same SNC word view as readCommon.
static inline float scalar(unsigned bits){
    return *reinterpret_cast<const float*>(&bits);
}

extern "C" void readAxisRecord(History*,Stream* in,AxisRecord* dest){
    AxisRecord* out=dest;
    const Byte*& p=in->at;
    Word mask=getWord(p);
    if(mask&1)out->point.x=scalar(getLong(p));
    if(mask&2)out->point.y=scalar(getLong(p));
    if(mask&4)out->point.z=scalar(getLong(p));
    if(mask&8)out->kind=getByte(p);
    // The second vector precedes the first on the wire.
    if(mask&32)readVec3(in,&out->vectors[1].value);
    if(mask&16)readVec3(in,&out->vectors[0].value);
    if(mask&64)readVec3(in,&out->vectors[2].value);
    if(mask&128)out->scale=scalar(getLong(p));
    if(mask&256)out->flags=getByte(p);
    if(mask&512)out->index=getWord(p);
}

extern "C" void readPointRecord(History*,Stream* in,PointRecord* dest){
    PointRecord* out=dest;
    const Byte*& p=in->at;
    Byte mask=getByte(p);
    // The mode is present even when no optional fields follow.
    Byte value=getByte(p);
    Byte* mode=&out->mode;
    *mode=value;
    if(mask&1){
        out->first=getLong(p);
        out->tag=getByte(p);
        out->second=getLong(p);
        readVec3(in,&out->point.value);
        out->flags=getByte(p);
        out->kind=getByte(p);
    }
    if(mask&2)out->amount=scalar(getLong(p));
    if(mask&4)out->extra=getByte(p);
}

extern "C" void readLabelRecord(History* history,Stream* in,LabelRecord* dest){
    LabelRecord* out=dest;
    const Byte*& p=in->at;
    Word mask=getWord(p);
    // Only the shared 32-byte prefix is passed through the existing record ABI.
    if(mask&1)readCommon(history,in,reinterpret_cast<Record*>(out));
    if(mask&2)out->kind=getByte(p);
    if(mask&4)out->amount=scalar(getLong(p));
    if(mask&8)out->flags=getByte(p);
    if(mask&16)out->mode=getByte(p);
    if(mask&32)readTextField(in,&out->label);
}
}
