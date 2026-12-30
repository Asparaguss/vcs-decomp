#include "../radar/sprite.hpp"
namespace clean_radar {
typedef unsigned short Index;
using clean_radar_icons::Sprite;
extern "C" {
extern int displayWidth,displayHeight;
extern const float* spriteCamera;
extern float reciprocalNear;
extern int spriteVertexCount,spriteIndexCount;
extern Vertex spriteVertices[];
extern Index spriteIndices[];
float readFloat_08890830(const float*);
void bindSpriteTexture(Texture* const*);
Texture* acquireSpriteTexture(const char*,const char*);
Box* initRect(Box*,float,float,float,float);
int drawIndexedSprites(int,Vertex*,int,Index*,int);
void fillUvVertices(Vertex*,const Box*,const Tint*,const Tint*,const Tint*,const Tint*,
                    float,float,float,float,float,float,float,float);
int spriteBatchFull();
void flushSpriteBatch();
void clearSprite(Sprite*);
}
static inline void emitSprite(Sprite* self)
{
    bindSpriteTexture(&self->texture);
    drawRadarPrimitive(5,radarVertexBuffer,4);
}
extern "C" {
Sprite* initSprite(Sprite* self)
{
    self->texture=0;
    return self;
}
void resetSpriteBatch()
{
    spriteVertexCount=0;
    spriteIndexCount=0;
    reciprocalNear=1.f/readFloat_08890830(spriteCamera);
    spriteDepth=65530.f;
    screenScaleX=displayWidth*(1.f/480.f);
    screenScaleY=displayHeight*(1.f/272.f);
}
void setSpriteScale(float x,float y)
{
    screenScaleX=x;
    screenScaleY=y;
}
int spriteBatchFull()
{
    return (spriteVertexCount>380) | (spriteIndexCount>1018);
}
void flushSpriteBatch()
{
    if(spriteVertexCount>0){
        setRadarState(7,reinterpret_cast<Raster*>(2));
        drawIndexedSprites(3,spriteVertices,spriteVertexCount,spriteIndices,spriteIndexCount);
        spriteVertexCount=0;
        spriteIndexCount=0;
    }
}
void clearSprite(Sprite* self)
{
    if(self->texture)self->texture=0;
}
void loadSprite(Sprite* self,const char* name)
{
    clearSprite(self);
    if(name)self->texture=acquireSpriteTexture(name,0);
}
void loadMaskedSprite(Sprite* self,const char* name,const char* mask)
{
    if(name && mask)self->texture=acquireSpriteTexture(name,mask);
}
void drawSpriteRect(Sprite* self,float x,float y,float width,float height,const Tint* color)
{
    setRadarState(4,0);
    setRadarState(6,0);
    Box area;
    setBoxVertices(initRect(&area,x,y,width+x,height+y),color,color,color,color,1);
    emitSprite(self);
    setRadarState(4,reinterpret_cast<Raster*>(1));
    setRadarState(6,reinterpret_cast<Raster*>(1));
}
void drawIcon(Sprite* self,const Box* area,Tint* color)
{
    setBoxVertices(area,color,color,color,color,1);
    emitSprite(self);
}
void drawShadedSprite(Sprite* self,const Box* area,const Tint* a,const Tint* b,const Tint* c,const Tint* d)
{
    setBoxVertices(area,a,b,c,d,1);
    emitSprite(self);
}
void drawSpriteQuad(Sprite* self,float x0,float y0,float x1,float y1,float x2,float y2,float x3,float y3,const Tint* color)
{
    x0=screenScaleX*x0;
    y0=screenScaleY*y0;
    x1=screenScaleX*x1;
    y1=screenScaleY*y1;
    x2=screenScaleX*x2;
    y2=screenScaleY*y2;
    x3=screenScaleX*x3;
    y3=screenScaleY*y3;
    setQuadVertices(x0,y0,x1,y1,x2,y2,x3,y3,color,color,color,color);
    emitSprite(self);
}
void drawUvSprite(Sprite* self,const Box* area,const Tint* color,
                  float u0,float v0,float u1,float v1,float u2,float v2,float u3,float v3)
{
    setUvVertices(area,color,color,color,color,u0,v0,u1,v1,u2,v2,u3,v3);
    emitSprite(self);
}
}
}
