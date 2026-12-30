#include "../script_memory/packet.hpp"
#include "../hinges/vehicle_parts.hpp"
namespace clean_channels {
extern "C" void writeChannels(Packet*,const Packed*,unsigned,Word);
extern "C" void writeVec3(Packet*,const Vec3*);
}
namespace clean_vehicle {
using clean_channels::Packet;
using clean_channels::Vec3;
using clean_channels::Packed;
using clean_channels::putByte;
using clean_channels::putWord;
using clean_channels::putLong;
using clean_channels::writeVec3;
using clean_channels::writeChannels;

struct RowOutput {
    float value[4];
    short first,second;
    Word pair;
};
extern "C" void writeMotionRow(void*,Packet*,const RowOutput*,unsigned);

// Both callers supply a 12-byte selection by value. SNC passes it
// indirectly in a3 and takes a private copy before reading the state.
struct DeltaMask { Word fields; Byte row[5],channels,pad[2]; };
struct DeltaState {
    Byte prefix[0x40];
    Vec3 position;
    Byte toVector[0x60-0x4c];
    Vec3 vector;
    Byte toData[0xb0-0x6c];
    Half valueB0,valueB2;
    Byte valueB4,valueB5,kind,valueB7;
    float amount,weight;
    Packed channels;
    Byte count,gap;
    RowOutput row[5];
    Byte value150,value151;
    Half value152;
    Byte value154;
    signed char value155;
    Half value156;
    Byte value158,value159,value15A;
};
// The owner points to two live objects when selected. The extra word at
// actor +0x904 is read only for kind 6 and only its low byte is sent.
struct DeltaActor { Byte prefix[0x904]; Word value; };
struct DeltaOwner {
    Byte prefix[0x68];
    DeltaActor* actor;
    Word gap;
    Entity* object;
};
typedef char validDelta[sizeof(DeltaState)==0x15c && sizeof(RowOutput)==24 &&
    sizeof(DeltaMask)==12 && sizeof(DeltaOwner)==0x74 && sizeof(DeltaActor)==0x908 ? 1 : -1];

// The packet preserves the raw bits of each float.
static inline void number(Packet* out,float value){
    putLong(out,*reinterpret_cast<const Word*>(&value));
}
static inline void small(Packet* out,signed char value){
    putByte(out,Byte(value));
}

extern "C" void writeMotionDelta(DeltaOwner* self,Packet* out,const DeltaState* in,DeltaMask mask)
{
    // At most five rows, as populated by 089d2304. Drop any selected
    // absent rows from the transmitted mask. Keep all other bits.
    Word fields=mask.fields;
    for(unsigned i=in->count;i<5;++i)fields&=~(128u<<i);
    putLong(out,fields);
    if(fields&1){
        putWord(out,Half(self->object->id));
        putByte(out,in->kind);
        if(in->kind==6)putByte(out,Byte(self->actor->value));
    }
    if(fields&8192)putWord(out,in->valueB2);
    if(fields&4096)putByte(out,in->valueB4);
    if(fields&(1<<26))putByte(out,in->valueB5);
    if(fields&2)putWord(out,in->valueB0);
    if(fields&4){
        const Vec3* position=&in->position;
        number(out,position->x);
        number(out,position->y);
    }
    if(fields&8){
        const Vec3* position=&in->position;
        number(out,position->z);
    }
    if(fields&16)number(out,in->amount);
    if(fields&32)number(out,in->weight);
    if(fields&64)putByte(out,in->count);
    for(unsigned i=0;i<in->count;++i)
        if(fields&(128u<<i))writeMotionRow(self,out,&in->row[i],mask.row[i]);
    if(fields&16384)putByte(out,in->channels.flags);
    // The channel mask on the wire is always all ones here.
    if(fields&32768)writeChannels(out,&in->channels,mask.channels,0xffff);
    if(fields&(1<<16))putByte(out,in->valueB7);
    if(fields&(1<<25))putByte(out,in->value159);
    if(fields&(1<<17))putByte(out,in->value150);
    if(fields&(1<<18))putByte(out,in->value151);
    if(fields&(1<<19))putWord(out,in->value152);
    if(fields&(1<<20))putByte(out,in->value154);
    if(fields&(1<<21))writeVec3(out,&in->vector);
    if(fields&(1<<22))small(out,in->value155);
    if(fields&(1<<23))putWord(out,in->value156);
    if(fields&(1<<24))putByte(out,in->value158);
    // The second bounded pass advances the row index without appending data.
    for(unsigned i=0;i<in->count;++i){}
    if(fields&(1<<27))putByte(out,in->value15A);
}
}
