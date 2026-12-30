#ifndef CLEAN_PACKET_HPP
#define CLEAN_PACKET_HPP
#include "channels.hpp"
#include "../text/types.hpp"
namespace clean_channels {
typedef unsigned short Word;
struct Stream { unsigned prefix;const Byte* at; };
struct Packet { Word used; } __attribute__((packed));
struct Vec3 { float x,y,z; };
struct Vec2 { float x,y; };
struct FourBytes { Byte a,b,c,d; };
union FloatWord { float value; unsigned bits; };
using clean_text::Text;

static inline void putByte(Packet* packet,unsigned byte)
{
    reinterpret_cast<Byte*>(packet)[packet->used++]=byte;
}
static inline void putWord(Packet* packet,Word value)
{
    putByte(packet,Byte(value));
    putByte(packet,Byte(value>>8));
}
static inline void putLong(Packet* packet,unsigned bits)
{
    putWord(packet,Word(bits&65535u));
    putWord(packet,Word(bits>>16));
}
static inline void putFloat(Packet* packet,float value)
{
    FloatWord word;
    word.value=value;
    putLong(packet,word.bits);
}
static inline Byte getByte(const Byte*& p){return *p++;}
static inline Word getWord(const Byte*& p)
{
    unsigned lo=getByte(p);
    unsigned hi=getByte(p);
    return Word(lo|(hi<<8));
}
static inline unsigned getLong(const Byte*& p)
{
    unsigned lo=getWord(p);
    unsigned hi=getWord(p);
    return lo|(hi<<16);
}
static inline float getFloat(const Byte*& p)
{
    FloatWord word;
    word.bits=getLong(p);
    return word.value;
}

static inline Byte fromStream(Stream* in){return *in->at++;}

}
#endif
