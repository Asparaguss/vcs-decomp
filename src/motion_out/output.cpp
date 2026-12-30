#include "../script_memory/packet.hpp"
#include "../hinges/vehicle_parts.hpp"
namespace clean_vehicle {
// The sign-extending writer accesses the same byte offsets as readTimedFields.
// This type describes its own source view at the packet API.
struct TimedOutput {
    Word initial[4];
    Word duration,deadline;
    Word other0,other1,other2,other3;
    Byte untouched[4];
    signed char first0,first1,first2,first3;
    signed char second0,second1,second2,second3;
    signed char last0,last1,last2,last3;
};
struct RowOutput {
    float value[4];
    short first,second;
    Word pair;
};
typedef char validSizes[sizeof(TimedOutput)==56 && sizeof(RowOutput)==24 ? 1 : -1];
extern "C" Word D_08bb3b4c;
using clean_channels::Packet;
using clean_channels::putByte;
using clean_channels::putWord;
using clean_channels::putLong;
// Preserve the raw 32-bit value on SNC, including signed zeros and NaNs.
static inline void number(Packet* out,float value){
    putLong(out,*reinterpret_cast<const Word*>(&value));
}
static inline void small(Packet* out,signed char value){
    putByte(out,Byte(value));
}
static inline void compact(Packet* out,short value){
    putWord(out,Half(value));
}

extern "C" void writeTimedFields(void*,Packet* out,const TimedOutput* data,unsigned fields){
    putByte(out,Byte(fields));
    if(fields&2){
        putLong(out,data->initial[0]);
        putLong(out,data->initial[1]);
        putLong(out,data->initial[3]);
        putLong(out,data->initial[2]);
        small(out,data->second0);
        small(out,data->second2);
        small(out,data->second1);
        small(out,data->second3);
    }
    if(fields&128){
        putLong(out,data->duration);
        // This time is stored relative to the live game tick, modulo 32 bits.
        putLong(out,data->deadline-D_08bb3b4c);
    }
    if(fields&1){
        putLong(out,data->other0);
        putLong(out,data->other1);
        putLong(out,data->other3);
        putLong(out,data->other2);
    }
    if(fields&4){
        small(out,data->first0);
        small(out,data->first1);
        small(out,data->first3);
        small(out,data->first2);
    }
    if(fields&16){
        small(out,data->last0);
        small(out,data->last1);
    }
    if(fields&32)small(out,data->last2);
    if(fields&64)small(out,data->last3);
}

extern "C" void writeMotionRow(void*,Packet* out,const RowOutput* data,unsigned fields){
    putByte(out,Byte(fields));
    if(fields&1)number(out,data->value[0]);
    if(fields&2)number(out,data->value[1]);
    if(fields&4)number(out,data->value[2]);
    if(fields&8)number(out,data->value[3]);
    if(fields&16)compact(out,data->first);
    if(fields&32)compact(out,data->second);
    if(fields&64)putWord(out,Half(data->pair));
    if(fields&128)putWord(out,Half(data->pair>>16));
}
}
