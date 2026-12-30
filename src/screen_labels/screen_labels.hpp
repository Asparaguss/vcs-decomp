#pragma once
#include "../script_labels/script_labels.hpp"
struct Colour {
    Byte r,g,b,a;
    Colour& operator=(const Colour& c) {
        r=c.r;g=c.g;b=c.b;a=c.a;
        return *this;
    }
};
struct ScreenLabel {
    Colour colour;
    U reserved;
    float scaleX,scaleY;
    float wrap;
    U data;
    Byte attribute,reserved2[3];
    float x,y;
    signed char flags;
    Half text[64];
};
typedef char validLabelSize[sizeof(ScreenLabel)==168?1:-1];
extern "C" {
extern Half screenLabelCount;
extern Byte screenLabelMode;
void insertNumbers(const Half*,int,int,int,int,int,int,Half*);
// The position and style setters rely on the caller passing a valid record index.
extern ScreenLabel screenLabels[];
Colour* radarTint(Colour*,Byte,Byte,Byte,Byte);
}
static inline float scalar(unsigned i){
    return *reinterpret_cast<float*>(&scriptParameters_08bc7408[i]);
}
