#ifndef VCS_RADAR_SPRITE_HPP
#define VCS_RADAR_SPRITE_HPP
namespace clean_radar {
typedef unsigned char Byte;
struct Raster {void* cached;};
struct Texture {Raster* raster;};
struct Tint {Byte r,g,b,a;};
struct Point {float x,y;};
struct Vertex {
    unsigned short u,v;
    Tint tint;
    short x,y;
    unsigned short z;
    unsigned short pad;
};
typedef char validVertex[sizeof(Vertex)==16?1:-1];
struct Box {float x0,y0,x1,y1;};
extern "C" {
    extern Vertex radarVertexBuffer[];
    extern float screenScaleX,screenScaleY,spriteDepth;
    void setBoxVertices(const Box*,const Tint*,const Tint*,const Tint*,const Tint*,Byte);
    void setQuadVertices(float,float,float,float,float,float,float,float,const Tint*,const Tint*,const Tint*,const Tint*);
    void setUvVertices(const Box*,const Tint*,const Tint*,const Tint*,const Tint*,float,float,float,float,float,float,float,float);
    void radarVertices(int,Point*,Point*,Tint*);
    void setRadarState(int,Raster*);
    int drawRadarPrimitive(int,Vertex*,int);
}
}
namespace clean_radar_icons { struct Sprite {clean_radar::Texture* texture;}; }
#endif
