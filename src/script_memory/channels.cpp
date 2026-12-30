#include "channels.hpp"
// 08a9d4c4 and 08a9d5b4. The channel numbers follow the guest field order.
namespace clean_channels {
struct Frame { unsigned prefix;float first,second,third,fourth,fifth,sixth,seventh,eighth,ninth,tenth;unsigned flags; };
typedef char CheckSize[(sizeof(Packed)==22 && sizeof(Frame)==48)?1:-1];
extern "C" {
int quantizeAngle(float);
Packed* encodeChannels(Packed* out,const Frame* input)
{
    out->flags=Byte(input->flags);
    if(out->flags&0x20){
        out->first=short(quantizeAngle(input->second));
        out->second=short(quantizeAngle(input->first));
    }
    if(out->flags&0x10){
        out->fifth=short(quantizeAngle(input->sixth));
        out->sixth=short(quantizeAngle(input->fifth));
        out->ninth=short(quantizeAngle(input->ninth));
        out->tenth=short(quantizeAngle(input->tenth));
    }
    if(out->flags&8){
        out->seventh=short(quantizeAngle(input->eighth));
        out->eighth=short(quantizeAngle(input->seventh));
    }
    if(out->flags&0xc0){
        out->third=short(quantizeAngle(input->fourth));
        out->fourth=short(quantizeAngle(input->third));
    }
    return out;
}

unsigned changedChannels(const Packed* current,const Packed* previous)
{
    Byte mask=0;
    if(current->flags&0x20){
        if(previous->first!=current->first)mask|=1;
        if(previous->second!=current->second)mask|=2;
    }
    if(current->flags&0x10){
        if(previous->fifth!=current->fifth)mask|=0x10;
        if(previous->sixth!=current->sixth)mask|=0x20;
        // The native mask is one byte. Its two highest candidates are truncated.
        if(previous->ninth!=current->ninth)mask|=0x200;
        if(previous->tenth!=current->tenth)mask|=0x100;
    }
    if(current->flags&8){
        if(previous->seventh!=current->seventh)mask|=0x40;
        if(previous->eighth!=current->eighth)mask|=0x80;
    }
    if(current->flags&0x80){
        if(previous->third!=current->third)mask|=4;
        if(previous->fourth!=current->fourth)mask|=8;
    }
    return mask&255;
}
}
}

