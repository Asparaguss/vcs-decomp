#include "../radar/sprite.hpp"
namespace clean_radar {
static inline void emitQuad()
{
    drawRadarPrimitive(5,radarVertexBuffer,4);
}
static inline void beginShape(int shade)
{
    setRadarState(1,0);
    setRadarState(5,reinterpret_cast<Raster*>(shade));
    setRadarState(4,0);
    setRadarState(6,0);
}
static inline void finishShape()
{
    emitQuad();
    setRadarState(4,reinterpret_cast<Raster*>(1));
    setRadarState(6,reinterpret_cast<Raster*>(1));
    setRadarState(5,reinterpret_cast<Raster*>(2));
}
extern "C" {
void bindSpriteTexture(Texture* const* current)
{
    if(!*current)setRadarState(1,0);
    else setRadarState(1,(*current)->raster);
}
void drawBox(const Box* area,const Tint* color,Byte mode)
{
    setBoxVertices(area,color,color,color,color,mode);
    beginShape(1);
    if(color->a==255)setRadarState(10,0);
    else setRadarState(10,reinterpret_cast<Raster*>(1));
    finishShape();
}
void emitBox(const Box* area,const Tint* color)
{
    setBoxVertices(area,color,color,color,color,1);
    emitQuad();
}
void drawScaledQuad(float x0,float y0,float x1,float y1,float x2,float y2,float x3,float y3,const Tint* color)
{
    setQuadVertices(screenScaleX*x0,screenScaleY*y0,screenScaleX*x1,screenScaleY*y1,
                    screenScaleX*x2,screenScaleY*y2,screenScaleX*x3,screenScaleY*y3,color,color,color,color);
    beginShape(1);
    if(color->a==255)setRadarState(10,0);
    else setRadarState(10,reinterpret_cast<Raster*>(1));
    finishShape();
}
void drawColorBox(const Box* area,const Tint* a,const Tint* b,const Tint* c,const Tint* d)
{
    setBoxVertices(area,a,b,c,d,1);
    setRadarState(1,0);
    setRadarState(4,0);
    setRadarState(6,0);
    setRadarState(10,0);
    emitQuad();
    setRadarState(4,reinterpret_cast<Raster*>(1));
    setRadarState(6,reinterpret_cast<Raster*>(1));
}
void drawColorQuad(float x0,float y0,float x1,float y1,float x2,float y2,float x3,float y3,
                   const Tint* a,const Tint* b,const Tint* c,const Tint* d)
{
    setQuadVertices(x0,y0,x1,y1,x2,y2,x3,y3,a,b,c,d);
    beginShape(2);
    if(a->a==255 && b->a==255 && c->a==255 && d->a==255)setRadarState(10,0);
    else setRadarState(10,reinterpret_cast<Raster*>(1));
    finishShape();
}
}
}
