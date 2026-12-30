#include "../hinges/vehicle_parts.hpp"
namespace clean_vehicle {
// The parent vehicle reader supplies its range starting at offset 0x1d4.
// This view ends exactly before the next field at offset 0x20c.
struct TimedFields {
    Word initial[4];
    Word duration,deadline;
    Word other[4];
    Byte untouched[4],first[4],second[4],last[4];
};
struct MotionRow {
    float value[4];
    Half first,second;
    Word pair;
};
typedef char validSizes[sizeof(TimedFields)==56 && sizeof(MotionRow)==24 ? 1 : -1];
extern "C" Word D_08bb3b4c;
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
    // Same 32-bit SNC payload view as the common motion reader.
    Word bits=readLong(p);
    return *reinterpret_cast<const float*>(&bits);
}

extern "C" void readTimedFields(void*,Reader* input,TimedFields* out){
    const volatile Byte*& p=input->current;
    Byte mask=*p++;
    if(mask&2){
        out->initial[0]=readLong(p);
        out->initial[1]=readLong(p);
        out->initial[3]=readLong(p);
        out->initial[2]=readLong(p);
        out->second[0]=*p++;
        out->second[2]=*p++;
        out->second[1]=*p++;
        out->second[3]=*p++;
    }
    if(mask&128){
        out->duration=readLong(p);
        out->deadline=readLong(p);
        // The serialized value is relative to the live tick count.
        out->deadline+=D_08bb3b4c;
    }
    if(mask&1){
        out->other[0]=readLong(p);
        out->other[1]=readLong(p);
        out->other[3]=readLong(p);
        out->other[2]=readLong(p);
    }
    if(mask&4){
        out->first[0]=*p++;
        out->first[1]=*p++;
        out->first[3]=*p++;
        out->first[2]=*p++;
    }
    if(mask&16){
        out->last[0]=*p++;
        out->last[1]=*p++;
    }
    if(mask&32)out->last[2]=*p++;
    if(mask&64)out->last[3]=*p++;
}

extern "C" void readMotionRow(void*,Reader* input,MotionRow* out){
    const volatile Byte*& p=input->current;
    Byte mask=*p++;
    if(mask&1)out->value[0]=readFloat(p);
    if(mask&2)out->value[1]=readFloat(p);
    if(mask&4)out->value[2]=readFloat(p);
    if(mask&8)out->value[3]=readFloat(p);
    if(mask&16)out->first=readHalf(p);
    if(mask&32)out->second=readHalf(p);
    // Independently selected halves preserve the other half of the word.
    if(mask&64)out->pair=(out->pair&~65535u)|readHalf(p);
    if(mask&128)out->pair=(out->pair&65535u)|(Word(readHalf(p))<<16);
}
}
