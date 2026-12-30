#ifndef VCS_CHANNEL_RECORD_HPP
#define VCS_CHANNEL_RECORD_HPP
#include "../script_memory/packet.hpp"
#include "../stream_index/index.hpp"
#include "../radar/sprite.hpp"
namespace clean_channels {
union Color { FourBytes bytes;clean_radar::Tint tint;unsigned rgba; };
struct Record {
    Byte prefix;
    const unsigned* methods;
    Color color;
    Vec2 position;
    float extentX,extentY,angle;
    Text text;
    Byte kind;
    Vec2 first;
    unsigned value;
    Byte mode;
    Vec2 second,third;
    unsigned tail;
    Byte extra;
};
typedef char validRecord[sizeof(Record)==0x54?1:-1];
struct History;
struct RecordMask { Word fields; Word shared; };
typedef char validMask[sizeof(RecordMask)==4?1:-1];
extern "C" Record* initRecord(Record*);
static inline bool sameText(const Text& a,const Text& b)
{
    return a.count==b.count && clean_index::comparePathPrefix(a.data,b.data,a.count)==0;
}
static inline bool samePair(const Vec2& a,const Vec2& b)
{
    return a.x==b.x && a.y==b.y;
}
}
#endif
