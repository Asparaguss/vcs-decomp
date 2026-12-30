#include "../radar/sprite.hpp"
namespace clean_radar {
static inline int texel(float v){float u=v*32768.f+0.5f;return int(u);}
static inline void setX(Vertex* p,int x){p->x=x;}
static inline void setY(Vertex* p,int y){p->y=y;}
static inline void setColor(Vertex* p,int r,int g,int b,int a)
{
    p->tint.r=r;
    p->tint.g=g;
    p->tint.b=b;
    p->tint.a=a;
}
static inline void scaleBox(Box& box)
{
    box.x0*=screenScaleX;
    box.y1*=screenScaleY;
    box.x1*=screenScaleX;
    box.y0*=screenScaleY;
}
extern "C" {
void setBoxVertices(const Box* area,const Tint* a,const Tint* b,const Tint* c,const Tint* d,Byte scale)
{
    Box box=*area;
    if(scale)scaleBox(box);
    setX(&radarVertexBuffer[0],short(box.x0));
    setY(&radarVertexBuffer[0],short(box.y1));
    radarVertexBuffer[0].z=int(spriteDepth);
    radarVertexBuffer[0].u=texel(0.f);
    radarVertexBuffer[0].v=texel(0.f);
    setColor(&radarVertexBuffer[0],c->r,c->g,c->b,c->a);
    setX(&radarVertexBuffer[1],short(box.x1));
    setY(&radarVertexBuffer[1],short(box.y1));
    radarVertexBuffer[1].z=int(spriteDepth);
    radarVertexBuffer[1].u=texel(1.f);
    radarVertexBuffer[1].v=texel(0.f);
    setColor(&radarVertexBuffer[1],d->r,d->g,d->b,d->a);
    setX(&radarVertexBuffer[2],short(box.x1));
    setY(&radarVertexBuffer[2],short(box.y0));
    radarVertexBuffer[2].z=int(spriteDepth);
    radarVertexBuffer[2].u=texel(1.f);
    radarVertexBuffer[2].v=texel(1.f);
    setColor(&radarVertexBuffer[2],b->r,b->g,b->b,b->a);
    setX(&radarVertexBuffer[3],short(box.x0));
    setY(&radarVertexBuffer[3],short(box.y0));
    radarVertexBuffer[3].z=int(spriteDepth);
    radarVertexBuffer[3].u=texel(0.f);
    radarVertexBuffer[3].v=texel(1.f);
    setColor(&radarVertexBuffer[3],a->r,a->g,a->b,a->a);
}
void setQuadVertices(float x0,float y0,float x1,float y1,float x2,float y2,float x3,float y3,
                     const Tint* a,const Tint* b,const Tint* c,const Tint* d)
{
    const float depth=spriteDepth;
    setX(&radarVertexBuffer[0],short(x2));
    setY(&radarVertexBuffer[0],short(y2));
    radarVertexBuffer[0].z=int(depth);
    radarVertexBuffer[0].u=texel(0.f);
    radarVertexBuffer[0].v=texel(0.f);
    setColor(&radarVertexBuffer[0],c->r,c->g,c->b,c->a);
    setX(&radarVertexBuffer[1],short(x3));
    setY(&radarVertexBuffer[1],short(y3));
    radarVertexBuffer[1].z=int(depth);
    radarVertexBuffer[1].u=texel(1.f);
    radarVertexBuffer[1].v=texel(0.f);
    setColor(&radarVertexBuffer[1],d->r,d->g,d->b,d->a);
    setX(&radarVertexBuffer[2],short(x1));
    setY(&radarVertexBuffer[2],short(y1));
    radarVertexBuffer[2].z=int(depth);
    radarVertexBuffer[2].u=texel(1.f);
    radarVertexBuffer[2].v=texel(1.f);
    setColor(&radarVertexBuffer[2],b->r,b->g,b->b,b->a);
    setX(&radarVertexBuffer[3],short(x0));
    setY(&radarVertexBuffer[3],short(y0));
    radarVertexBuffer[3].z=int(depth);
    radarVertexBuffer[3].u=texel(0.f);
    radarVertexBuffer[3].v=texel(1.f);
    setColor(&radarVertexBuffer[3],a->r,a->g,a->b,a->a);
}
void setUvVertices(const Box* area,const Tint* a,const Tint* b,const Tint* c,const Tint* d,
                  float u0,float v0,float u1,float v1,float u2,float v2,float u3,float v3)
{
    Box box=*area;
    scaleBox(box);
    setX(&radarVertexBuffer[0],short(box.x0));
    setY(&radarVertexBuffer[0],short(box.y1));
    radarVertexBuffer[0].z=int(spriteDepth);
    radarVertexBuffer[0].u=texel(u0);
    radarVertexBuffer[0].v=texel(v0);
    setColor(&radarVertexBuffer[0],c->r,c->g,c->b,c->a);
    setX(&radarVertexBuffer[1],short(box.x1));
    setY(&radarVertexBuffer[1],short(box.y1));
    radarVertexBuffer[1].z=int(spriteDepth);
    radarVertexBuffer[1].u=texel(u1);
    radarVertexBuffer[1].v=texel(v1);
    setColor(&radarVertexBuffer[1],d->r,d->g,d->b,d->a);
    setX(&radarVertexBuffer[2],short(box.x1));
    setY(&radarVertexBuffer[2],short(box.y0));
    radarVertexBuffer[2].z=int(spriteDepth);
    radarVertexBuffer[2].u=texel(u3);
    radarVertexBuffer[2].v=texel(v3);
    setColor(&radarVertexBuffer[2],b->r,b->g,b->b,b->a);
    setX(&radarVertexBuffer[3],short(box.x0));
    setY(&radarVertexBuffer[3],short(box.y0));
    radarVertexBuffer[3].z=int(spriteDepth);
    radarVertexBuffer[3].u=texel(u2);
    radarVertexBuffer[3].v=texel(v2);
    setColor(&radarVertexBuffer[3],a->r,a->g,a->b,a->a);
}
void radarVertices(int count,Point* screen,Point* uv,Tint* color)
{
    const float z=spriteDepth;
    for(int i=0;i<count;++i){
        float x=screen[i].x,y=screen[i].y;
        setX(&radarVertexBuffer[i],short(x));
        setY(&radarVertexBuffer[i],short(y));
        radarVertexBuffer[i].z=int(z-1.f);
        radarVertexBuffer[i].u=texel(uv[i].x);
        radarVertexBuffer[i].v=texel(uv[i].y);
        setColor(&radarVertexBuffer[i],color->r,color->g,color->b,color->a);
    }
}
void setWhiteVertices(int count,Point* screen)
{
    const float z=spriteDepth;
    for(int i=0;i<count;++i){
        float x=screen[i].x,y=screen[i].y;
        setX(&radarVertexBuffer[i],short(x));
        setY(&radarVertexBuffer[i],short(y));
        radarVertexBuffer[i].z=int(z);
        int white=255;
        setColor(&radarVertexBuffer[i],white,white,white,white);
    }
}
void fillUvVertices(Vertex* out,const Box* area,const Tint* a,const Tint* b,const Tint* c,const Tint* d,
                   float u0,float v0,float u1,float v1,float u2,float v2,float u3,float v3)
{
    Box box=*area;
    scaleBox(box);
    const float depth=spriteDepth;
    float x0=box.x0;
    float y1=box.y1;
    setX(&out[0],short(x0));
    setY(&out[0],short(y1));
    out[0].z=int(depth);
    out[0].u=texel(u0);
    out[0].v=texel(v0);
    setColor(&out[0],c->r,c->g,c->b,c->a);
    setX(&out[1],short(box.x1));
    setY(&out[1],short(box.y1));
    out[1].z=int(depth);
    out[1].u=texel(u1);
    out[1].v=texel(v1);
    setColor(&out[1],d->r,d->g,d->b,d->a);
    setX(&out[2],short(box.x1));
    setY(&out[2],short(box.y0));
    out[2].z=int(depth);
    out[2].u=texel(u3);
    out[2].v=texel(v3);
    setColor(&out[2],b->r,b->g,b->b,b->a);
    setX(&out[3],short(box.x0));
    setY(&out[3],short(box.y0));
    out[3].z=int(depth);
    out[3].u=texel(u2);
    out[3].v=texel(v2);
    setColor(&out[3],a->r,a->g,a->b,a->a);
}
}
}
