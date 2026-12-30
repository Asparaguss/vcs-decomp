#include "../radar/sprite.hpp"
namespace clean_radar {
typedef unsigned short Index;
extern "C" {
extern int spriteVertexCount,spriteIndexCount;
extern Vertex spriteVertices[];
extern Index spriteIndices[];
void fillUvVertices(Vertex*,const Box*,const Tint*,const Tint*,const Tint*,const Tint*,
                    float,float,float,float,float,float,float,float);
int spriteBatchFull();
void flushSpriteBatch();
void addSpriteQuad(const Box* area,const Tint* color,
                   float u0,float v0,float u1,float v1,float u2,float v2,float u3,float v3)
{
    fillUvVertices(&spriteVertices[spriteVertexCount],area,color,color,color,color,u0,v0,u1,v1,u2,v2,u3,v3);
    Index* out=&spriteIndices[spriteIndexCount];
    Index start=Index(spriteVertexCount);
    unsigned base=start&0xffff;
    out[0]=start;
    out[1]=base+1;
    out[2]=base+2;
    out[3]=base+3;
    out[4]=start;
    out[5]=base+2;
    spriteIndexCount+=6;
    spriteVertexCount+=4;
    if(spriteBatchFull())flushSpriteBatch();
}
}
}
