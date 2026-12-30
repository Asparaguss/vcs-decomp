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
extern "C" {
extern float particleDepth;

// Use four disjoint vertices. UVs cover the full texture. The pad is untouched.
void fillParticleBox(Vertex* out,const Box* area,const Tint* a,const Tint* b,const Tint* c,const Tint* d)
{
    const float depth=particleDepth;
    Vertex* v0=&out[0];
    setX(v0,short(area->x0));
    setY(v0,short(area->y1));
    v0->z=int(depth);
    v0->u=texel(0.f);
    v0->v=texel(0.f);
    setColor(v0,c->r,c->g,c->b,c->a);
    Vertex* v1=&out[1];
    setX(v1,short(area->x1));
    setY(v1,short(area->y1));
    v1->z=int(depth);
    v1->u=texel(1.f);
    v1->v=texel(0.f);
    setColor(v1,d->r,d->g,d->b,d->a);
    Vertex* v2=&out[2];
    setX(v2,short(area->x1));
    setY(v2,short(area->y0));
    v2->z=int(depth);
    v2->u=texel(1.f);
    v2->v=texel(1.f);
    setColor(v2,b->r,b->g,b->b,b->a);
    Vertex* v3=&out[3];
    setX(v3,short(area->x0));
    setY(v3,short(area->y0));
    v3->z=int(depth);
    v3->u=texel(0.f);
    v3->v=texel(1.f);
    setColor(v3,a->r,a->g,a->b,a->a);
}

void fillParticleQuad(Vertex* out,float x0,float y0,float x1,float y1,float x2,float y2,float x3,float y3,
                     const Tint* a,const Tint* b,const Tint* c,const Tint* d)
{
    const float depth=particleDepth;
    Vertex* v0=&out[0];
    setX(v0,short(x2));
    setY(v0,short(y2));
    v0->z=int(depth);
    v0->u=texel(0.f);
    v0->v=texel(0.f);
    setColor(v0,c->r,c->g,c->b,c->a);
    Vertex* v1=&out[1];
    setX(v1,short(x3));
    setY(v1,short(y3));
    v1->z=int(depth);
    v1->u=texel(1.f);
    v1->v=texel(0.f);
    setColor(v1,d->r,d->g,d->b,d->a);
    Vertex* v2=&out[2];
    setX(v2,short(x1));
    setY(v2,short(y1));
    v2->z=int(depth);
    v2->u=texel(1.f);
    v2->v=texel(1.f);
    setColor(v2,b->r,b->g,b->b,b->a);
    Vertex* v3=&out[3];
    setX(v3,short(x0));
    setY(v3,short(y0));
    v3->z=int(depth);
    v3->u=texel(0.f);
    v3->v=texel(1.f);
    setColor(v3,a->r,a->g,a->b,a->a);
}

typedef unsigned short Index;
extern float particleDepthZero,particleReciprocalNear;
extern float D_08bb3bd0,D_08bb3bd4;
extern const float* spriteCamera;
extern int particleCount,particleStateOverride;
extern Vertex spriteVertices[];
extern Index spriteIndices[];
float readFloat_08890830(const float*);
int drawIndexedSprites(int,Vertex*,int,Index*,int);

float projectParticleDepth(float z)
{
    if(z==0.f)return 65530.f;
    float nearZ=D_08bb3bd0;
    float farZ=D_08bb3bd4;
    return (z-nearZ)*(-65530.f)*farZ/((farZ-nearZ)*z)+65530.f;
}

void clearParticleDepth()
{
    particleDepth=65530.f;
    particleDepthZero=0.f;
}

void beginParticles()
{
    particleReciprocalNear=1.f/readFloat_08890830(spriteCamera);
    clearParticleDepth();
}

// The two state values are encoded tokens. No Raster is dereferenced here.
void flushParticles()
{
    if(particleCount>0){
        if(particleStateOverride){
            setRadarState(4,0);
            drawIndexedSprites(3,spriteVertices,4*particleCount,spriteIndices,6*particleCount);
            setRadarState(4,reinterpret_cast<Raster*>(1));
        }else{
            drawIndexedSprites(3,spriteVertices,4*particleCount,spriteIndices,6*particleCount);
        }
        particleCount=0;
    }
}
}
}
