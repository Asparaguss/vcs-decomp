#include "../radar/sprite.hpp"
namespace clean_font_pair {
using clean_radar::Tint;
using clean_radar::Byte;
extern "C" {
void writeWord_08b0c498(unsigned);
void resetFont();
void setFontScale(float);
void writeByte_08b0c510(unsigned);
Tint* radarTint(Tint*,int,int,int,int);
void setFontTint(const Tint*);

static inline Tint* compose(Tint* out,Byte r,Byte g,Byte b,Byte a)
{
    Byte rValue=r;
    Byte gValue=g;
    Byte bValue=b;
    Byte aValue=a;
    out->r=rValue;
    out->g=gValue;
    out->b=bValue;
    out->a=aValue;
    return out;
}

void applyBrightFont(Byte highlight)
{
    writeWord_08b0c498(1);
    resetFont();
    setFontScale(0.6f);
    writeByte_08b0c510(0);
    if(!highlight){
        Tint red,green,blue,alpha,selected;
        setFontTint(compose(&selected,
            radarTint(&red,30,255,255,255)->r,
            radarTint(&green,30,255,255,255)->g,
            radarTint(&blue,30,255,255,255)->b,
            radarTint(&alpha,30,255,255,255)->a));
    }else{
        Tint red,green,blue,alpha,selected;
        setFontTint(compose(&selected,
            radarTint(&red,255,236,147,255)->r,
            radarTint(&green,255,236,147,255)->g,
            radarTint(&blue,255,236,147,255)->b,
            radarTint(&alpha,255,236,147,255)->a));
    }
}
void applyDarkFont(Byte highlight)
{
    writeWord_08b0c498(1);
    resetFont();
    setFontScale(0.6f);
    writeByte_08b0c510(0);
    if(!highlight){
        Tint red,green,blue,alpha,selected;
        setFontTint(compose(&selected,
            radarTint(&red,0,105,105,255)->r,
            radarTint(&green,0,105,105,255)->g,
            radarTint(&blue,0,105,105,255)->b,
            radarTint(&alpha,0,105,105,255)->a));
    }else{
        Tint red,green,blue,alpha,selected;
        setFontTint(compose(&selected,
            radarTint(&red,105,86,7,255)->r,
            radarTint(&green,105,86,7,255)->g,
            radarTint(&blue,105,86,7,255)->b,
            radarTint(&alpha,105,86,7,255)->a));
    }
}
}
}
