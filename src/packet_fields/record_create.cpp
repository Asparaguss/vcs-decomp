#include "record.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
extern Heap positionHeap;
}
}
namespace clean_text {
using namespace clean_heap;
extern "C" {
void initText(Text*,const char*,U);
extern char emptyText;
}
}
namespace clean_channels {
using clean_text::initText;
using clean_text::emptyText;
using clean_heap::positionHeap;
using clean_heap::allocateImage;
extern "C" {
extern const unsigned vtable_08ba963c[];
Record* initCommon(Record*);
Record* positionCommon(Record*,float,float,float,float);
Record* copyCommon(Record*,const Record*);
}
static inline void clearText(Text* text)
{
    text->count=0;
    text->data=&emptyText;
}
static inline void copyVec(Vec2* out,const Vec2* in){*out=*in;}
static inline void assignVec(Vec2* out,const Vec2& in)
{
    out->x=in.x;
    out->y=in.y;
}
struct Displacement {
    float x,y;
    Displacement(float a,float b):x(a),y(b){}
};
static inline void assignDelta(Vec2* out,const Displacement& step)
{
    out->x=step.x;
    out->y=step.y;
}
extern "C" {
Record* initRecord(Record* self)
{
    initCommon(self);
    self->methods=vtable_08ba963c;
    clearText(&self->text);
    return self;
}
Record* positionRecord(Record* self,float x,float y,int mode)
{
    positionCommon(self,x,y,0.f,0.f);
    self->methods=vtable_08ba963c;
    clearText(&self->text);
    self->kind=0;
    self->first.x=0.7f;
    self->first.y=0.8f;
    self->value=480;
    self->mode=mode;
    self->second.x=0.f;
    self->second.y=0.f;
    self->third.x=x;
    self->third.y=y;
    self->tail=0;
    self->extra=1;
    return self;
}
void advanceRecord(Record* self)
{
    self->position.x+=self->second.x;
    self->position.y+=self->second.y;
    if((self->second.x<0.f && self->position.x<=self->third.x) ||
       (self->second.x>0.f && self->position.x>=self->third.x) ||
       (self->second.y<0.f && self->position.y<=self->third.y) ||
       (self->second.y>0.f && self->position.y>=self->third.y)){
        assignVec(&self->position,self->third);
        Displacement zero(0.f,0.f);
        assignDelta(&self->second,zero);
    }
}
bool sameRecord(const Record* a,const Record* b)
{
    return a->kind==b->kind && samePair(a->first,b->first) && a->value==b->value &&
           a->mode==b->mode && samePair(a->second,b->second) && samePair(a->third,b->third) &&
           sameText(a->text,b->text) && a->tail==b->tail;
}
Record* cloneRecord(History*,const Record* in)
{
    Record* result=0;
    Record* out=static_cast<Record*>(allocateImage(&positionHeap,sizeof(Record)));
    if(out){
        copyCommon(out,in);
        out->methods=vtable_08ba963c;
        initText(&out->text,in->text.data,in->text.count);
        out->kind=in->kind;
        copyVec(&out->first,&in->first);
        out->value=in->value;
        out->mode=in->mode;
        copyVec(&out->second,&in->second);
        copyVec(&out->third,&in->third);
        out->tail=in->tail;
        out->extra=in->extra;
        result=out;
    }
    return result;
}
}
}
