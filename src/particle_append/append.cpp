#include "../radar/sprite.hpp"
namespace clean_radar {
typedef unsigned short Index;
extern "C" {
extern int particleCount,particleStateOverride;
extern Vertex spriteVertices[];
extern Index spriteIndices[];
extern float particleWaveA[1024],particleWaveB[1024];
Box* initRect(Box*,float,float,float,float);
void fillParticleBox(Vertex*,const Box*,const Tint*,const Tint*,const Tint*,const Tint*);
void fillParticleQuad(Vertex*,float,float,float,float,float,float,float,float,
                      const Tint*,const Tint*,const Tint*,const Tint*);
void flushParticles();

// The caller supplies a byte intensity in a short argument and a byte alpha.
// Each append reserves four vertices and six indices. Entry count is 0 through 95.
void appendParticleBox(float x,float y,float w,float h,const Tint* color,short gain,int alpha)
{
    particleStateOverride=1;
    Box box;
    float cx=x,cy=y;
    Tint tint;
    tint.r=(color->r*gain)>>8;
    tint.g=(color->g*gain)>>8;
    tint.b=(color->b*gain)>>8;
    tint.a=alpha;
    fillParticleBox(&spriteVertices[4*particleCount],initRect(&box,cx-w,cy-h,cx+w,cy+h),
                    &tint,&tint,&tint,&tint);
    Index* out=&spriteIndices[6*particleCount];
    Index start=Index(4*particleCount);
    unsigned base=start&0xffff;
    out[0]=start;
    out[1]=base+1;
    out[2]=base+2;
    out[3]=base+3;
    out[4]=start;
    out[5]=base+2;
    if(++particleCount>=96)flushParticles();
}

void appendParticleQuad(float x,float y,float w,float h,float angle,const Tint* color,short gain,int alpha)
{
    particleStateOverride=1;
    // The table wraps every turn. Finite, in-range values truncate toward zero.
    int index=int(angle*1024.0f/6.283185307179586f)&1023;
    float b=particleWaveB[index],a=particleWaveA[index];
    float bh=b*h;
    float bw=b*w;
    float x0=x+a*w-bh;
    float y0=y-a*h-bw;
    float x1=x+a*w+bh;
    float y1=y+a*h-bw;
    Tint tint;
    tint.r=(color->r*gain)>>8;
    tint.g=(color->g*gain)>>8;
    tint.b=(color->b*gain)>>8;
    tint.a=alpha;
    fillParticleQuad(&spriteVertices[4*particleCount],
                     x0,y0,x1,y1,
                     x-a*w-bh,y-a*h+bw,x-a*w+bh,y+a*h+bw,
                     &tint,&tint,&tint,&tint);
    Index* out=&spriteIndices[6*particleCount];
    Index start=Index(4*particleCount);
    unsigned base=start&0xffff;
    out[0]=start;
    out[1]=base+1;
    out[2]=base+2;
    out[3]=base+3;
    out[4]=start;
    out[5]=base+2;
    if(++particleCount>=96)flushParticles();
}
}
}
