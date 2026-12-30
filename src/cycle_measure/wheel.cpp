#include "../frame/frame.hpp"

namespace clean_cycle {
struct Cycle {
    Byte base[0x5c];
    const unsigned* methods;
    Byte toKind[0x354-0x60];
    int kind;
    Byte toHeights[0x514-0x358];
    float front,back,frontBase,backBase;
    Byte toFlags[0x55c-0x524];
    Byte flags[2];
    Byte toState[0x5e4-0x55e];
    int state;
    Byte toWheels[0x610-0x5e8];
    RenderFrame *frontWheel,*rearWheel;
    Byte toMotion[0x630-0x618];
    float motion[6],span,weight;
    Byte active,pad[0x660-0x651];
};
typedef char validCycle[sizeof(Cycle)==0x660 ? 1 : -1];
extern "C" {
float angleFromSlope(float,float);

void measureCycle(Cycle* self,float* height,float* angle){
    float front=self->front-self->frontBase;
    float back=self->back-self->backBase;
    *height=self->weight*back+(1.0f-self->weight)*front;
    float dz=front-back;
    float a;
    float length=self->span;
    if(dz==0 && length==0)a=0;
    else a=angleFromSlope(dz,length);
    *angle=a;
}
}
}
