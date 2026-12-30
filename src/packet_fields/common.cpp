#include "record.hpp"
namespace clean_radar {
extern "C" Tint* radarTint(Tint*,int,int,int,int);
}
namespace clean_channels {
extern "C" {
extern const unsigned vtable_08ba957c[];
void readVec2(Stream*,Vec2*);
void readFourBytes(Stream*,FourBytes*);
}
// SNC 1.2 Allegrex bit reinterpretation. Its union form spills through the stack.
static inline float wordValue(unsigned bits)
{
    return *reinterpret_cast<const float*>(&bits);
}
static inline bool nearValue(float a,float b)
{
    float delta=a-b;
    return delta>-0.000001f && delta<=0.000001f;
}
static inline bool sameColor(const FourBytes& x,const FourBytes& y)
{
    return x.a==y.a && x.b==y.b && x.c==y.c && x.d==y.d;
}
static inline bool differs(const FourBytes& x,const FourBytes& y){return !sameColor(x,y);}
extern "C" {
Record* initCommon(Record* self)
{
    self->prefix=0;
    self->methods=vtable_08ba957c;
    clean_radar::radarTint(&self->color.tint,255,255,255,255);
    self->position.x=0.f;
    self->position.y=0.f;
    self->extentX=0.f;
    self->extentY=0.f;
    self->angle=0.f;
    return self;
}
Record* positionCommon(Record* self,float x,float y,float a,float b)
{
    self->prefix=0;
    self->methods=vtable_08ba957c;
    clean_radar::radarTint(&self->color.tint,255,255,255,255);
    self->position.x=x;
    self->position.y=y;
    self->extentX=a;
    self->extentY=b;
    self->angle=0.f;
    return self;
}
Record* copyCommon(Record* self,const Record* src)
{
    self->prefix=0;
    self->methods=vtable_08ba957c;
    self->color=src->color;
    self->position.x=src->position.x;
    self->position.y=src->position.y;
    self->extentX=src->extentX;
    self->extentY=src->extentY;
    self->angle=src->angle;
    return self;
}
void readCommon(History*,Stream* in,Record* dest)
{
    Record* out=dest;
    const Byte*& here=in->at;
    Word fields=getWord(here);
    if(fields&1)readVec2(in,&out->position);
    if(fields&2)out->extentX=wordValue(getLong(here));
    if(fields&4)out->extentY=wordValue(getLong(here));
    if(fields&8)readFourBytes(in,&out->color.bytes);
    if(fields&16)out->angle=wordValue(getLong(here));
}
void compareCommon(History*,const Record* a,const Record* b,Word* mask)
{
    Word& fields=*mask;
    if(!nearValue(b->position.x,a->position.x) || !nearValue(b->position.y,a->position.y))fields|=1;
    if(!nearValue(b->extentX,a->extentX))fields|=2;
    if(!nearValue(b->extentY,a->extentY))fields|=4;
    if(differs(b->color.bytes,a->color.bytes))fields|=8;
    if(b->angle!=a->angle)fields|=16;
}
}
}
