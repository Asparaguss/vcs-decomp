#include "../memory/allocator.hpp"
#include "../radar/sprite.hpp"
using clean_radar::Tint;
using clean_radar::Box;
typedef unsigned short Word;
using namespace clean_heap;
extern "C" {
extern void** activeFonts;
extern float D_08bb251c;
extern Byte D_08bb2520;
extern U D_08bb2524,D_08bb2534;
U readWord_08b0c4a0();
void writeFloat_08974134(float*,float);
void writeByte_08974144(Byte*,U);
void writeWord_08974154(U*,U);
void writeWord_08974950(U*,U);
void setFontTint(const Tint*);
void setFontBox(const Box*);
void writeByte_08b0c510(U);
void setFontEffectA(Byte,const Tint*);
void setFontEffectB(Byte,const Tint*);

static inline Box* applyEmptyRect(Box* box)
{
    box->x0=1000000.0f;
    box->y1=1000000.0f;
    box->x1=-1000000.0f;
    box->y0=-1000000.0f;
    return box;
}

Box* emptyRect(Box* box)
{
    return applyEmptyRect(box);
}

Box* clearRectBounds(Box* box)
{
    return applyEmptyRect(box);
}

static inline Box* applyMakeRect(Box* box,float x0,float y1,float x1,float y0)
{
    box->x0=x0;
    box->y1=y1;
    box->x1=x1;
    box->y0=y0;
    return box;
}

Box* makeRect(Box* box,float x0,float y1,float x1,float y0)
{
    return applyMakeRect(box,x0,y1,x1,y0);
}

Box* initRect(Box* box,float x0,float y1,float x1,float y0)
{
    return applyMakeRect(box,x0,y1,x1,y0);
}

void widenLabel(const char* label,Word* dst)
{
    while(*label){
        *dst=Byte(*label);
        ++label;
        ++dst;
    }
    *dst=0;
}
void setFontScale(float value)
{
    D_08bb251c=value;
    writeFloat_08974134(static_cast<float*>(activeFonts[readWord_08b0c4a0()]),D_08bb251c);
}
void setFontFlag(U value)
{
    D_08bb2520=value;
    writeByte_08974144(static_cast<Byte*>(activeFonts[readWord_08b0c4a0()]),D_08bb2520);
}
void setJustification(U value)
{
    D_08bb2524=value;
    writeWord_08974154(static_cast<U*>(activeFonts[readWord_08b0c4a0()]),D_08bb2524);
}
void setFontMode(U value)
{
    D_08bb2534=value;
    writeWord_08974950(static_cast<U*>(activeFonts[readWord_08b0c4a0()]),D_08bb2534);
}
static inline Tint* tintColor(Tint* tint,Byte r,Byte g,Byte b,Byte a)
{
    tint->r=r;
    tint->g=g;
    tint->b=b;
    tint->a=a;
    return tint;
}
void resetFont()
{
    Tint tint;
    setFontTint(tintColor(&tint,255,255,255,255));
    Box area;
    setFontBox(makeRect(&area,0.f,0.f,478.f,270.f));
    writeByte_08b0c510(1);
    setFontScale(1.f);
    setFontFlag(1);
    setJustification(0);
    setFontEffectA(0,tintColor(&tint,255,0,0,255));
    setFontEffectB(0,tintColor(&tint,0,0,0,128));
    setFontMode(2);
}
}
