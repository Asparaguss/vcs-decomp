#include "../font_colors/font.hpp"
namespace clean_font {
using clean_radar::Tint;
extern "C" {
Box* initRect(Box*,float,float,float,float);
Tint* radarTint(Tint*,int,int,int,int);
void drawBox(const Box*,const Tint*,Byte);
extern int displayWidth,displayHeight;
void setHudClip(int,int,int,int);

void fillTextBackground(Byte*,const Box* box,int expansion,const Color* color){
    Box rect;
    Tint tint;
    drawBox(initRect(&rect,box->x0-expansion,box->y1-expansion,box->x1+expansion,box->y0+expansion),
            radarTint(&tint,color->r,color->g,color->b,color->a),1);
}

void drawTextFrame(Byte*,const Box* box,int expansion,const Color* color){
    Box rect;
    Tint tint;
    drawBox(initRect(&rect,box->x0-expansion,box->y1-expansion,box->x1+expansion,box->y1-expansion+1.0f),
            radarTint(&tint,color->r,color->g,color->b,color->a),1);
    drawBox(initRect(&rect,box->x0-expansion,box->y0+expansion,box->x1+expansion,box->y0+expansion-1.0f),
            radarTint(&tint,color->r,color->g,color->b,color->a),1);
    drawBox(initRect(&rect,box->x0-expansion,box->y1-expansion,box->x0-expansion+1.0f,box->y0+expansion),
            radarTint(&tint,color->r,color->g,color->b,color->a),1);
    drawBox(initRect(&rect,box->x1+expansion,box->y1-expansion,box->x1+expansion-1.0f,box->y0+expansion),
            radarTint(&tint,color->r,color->g,color->b,color->a),1);
}

void clearTextClip(Byte*){
    setHudClip(0,0,displayWidth,displayHeight);
}

void setTextFrame(Byte* font,int enabled,const Color* color){
    font[59]=Byte(enabled);
    Color* out=reinterpret_cast<Color*>(font+60);
    Byte r=color->r;
    Byte g=color->g;
    Byte b=color->b;
    out->r=r;
    Byte a=color->a;
    out->g=g;
    out->b=b;
    out->a=a;
}

void setTextBackground(Byte* font,int enabled,const Color* color){
    font[64]=Byte(enabled);
    Color* out=reinterpret_cast<Color*>(font+65);
    Byte r=color->r;
    Byte g=color->g;
    Byte b=color->b;
    out->r=r;
    Byte a=color->a;
    out->g=g;
    out->b=b;
    out->a=a;
}
}
}
