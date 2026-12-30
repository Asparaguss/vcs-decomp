#include "packet.hpp"
namespace clean_channels {
static inline void putShort(Packet* packet, short value)
{
    putWord(packet,Word(value));
}
static inline Word getWord(Stream* in)
{
    unsigned lo=*in->at++;
    unsigned hi=*in->at++;
    return Word(lo|(hi<<8));
}

extern "C" {
// 08a9d6dc. The packet cursor is a little-endian 16-bit byte offset.
void writeChannels(Packet* out,const Packed* in,unsigned flags,Word mask)
{
    putWord(out,mask);
    if(mask&1)putShort(out,in->first);
    if(mask&2)putShort(out,in->second);
    if(mask&0x10)putShort(out,in->fifth);
    if(mask&0x20)putShort(out,in->sixth);
    if(mask&0x40)putShort(out,in->seventh);
    if(mask&0x80)putShort(out,in->eighth);
    if(mask&4)putShort(out,in->third);
    if(mask&8)putShort(out,in->fourth);
    if(mask&0x200)putShort(out,in->ninth);
    if(mask&0x100)putShort(out,in->tenth);
}
// 08a9dbc8. The caller has already stored the flags byte.
void readChannels(Stream* in,Packed* out)
{
    Word mask=getWord(in);
    if(mask&1)out->first=short(getWord(in));
    if(mask&2)out->second=short(getWord(in));
    if(mask&0x10)out->fifth=short(getWord(in));
    if(mask&0x20)out->sixth=short(getWord(in));
    if(mask&0x40)out->seventh=short(getWord(in));
    if(mask&0x80)out->eighth=short(getWord(in));
    if(mask&4)out->third=short(getWord(in));
    if(mask&8)out->fourth=short(getWord(in));
    if(mask&0x200)out->ninth=short(getWord(in));
    if(mask&0x100)out->tenth=short(getWord(in));
}
}
}

