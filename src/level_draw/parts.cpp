#include "part_view.hpp"
namespace clean_atomic {
extern "C" {
extern Vec* eyePoint;
extern float alphaRangeSq;
void drawAlphaLevel(Level*,U);
float frameDistanceSquared(Frame*);
U readWord_0894530c(const U*);
extern float nearPartSq,farPartSq,closePartSq,testPartSq,vehicleRangeSq,clumpPitch;
short readShort_089452f4(const short*);
void syncFrame(Frame*);
float partFacing(const Matrix*,const Matrix*,int);
int enqueueLevel(Level*,float,Byte);
static inline const Matrix* matrix(Frame* f){syncFrame(f);return &f->world;}
static inline const Matrix* partMatrix(Level* level){return matrix(static_cast<Frame*>(level->header.frame));}
static inline int partFlags(Level* level){return readShort_089452f4(reinterpret_cast<short*>(level));}
Level* drawNearPart(Level* level)
{
    if(nearPartSq>vehicleRangeSq){
        Frame* root=parent(level);
        int flags=partFlags(level);
        if(testPartSq<vehicleRangeSq && !(flags&0x800) && clumpPitch<0.2f){
            const Matrix* part=partMatrix(level);
            float facing=partFacing(part,matrix(root),flags);
            if(facing>0.0f && ((flags&0x100) || facing*facing>vehicleRangeSq*0.1f))return level;
        }
        drawDefaultLevel(level);
    }
    return level;
}

Level* queueNearPart(Level* level)
{
    if(nearPartSq>vehicleRangeSq){
        Frame* root=parent(level);
        const Matrix* part=partMatrix(level);
        int flags=partFlags(level);
        float facing=partFacing(part,matrix(root),flags);
        if(testPartSq<vehicleRangeSq && !(flags&0x800) && clumpPitch<0.2f){
            if(facing>0.0f && ((flags&0x100) || facing*facing>vehicleRangeSq*0.1f))return level;
        }
        if(flags&0x40){
            if(!enqueueLevel(level,vehicleRangeSq-0.0001f,0))drawDefaultLevel(level);
            return level;
        }else if(!enqueueLevel(level,vehicleRangeSq+facing,0))drawDefaultLevel(level);
    }
    return level;
}

Level* queueMidPart(Level* level)
{
    if(vehicleRangeSq>=closePartSq && farPartSq>vehicleRangeSq){
        Frame* root=parent(level);
        const Matrix* part=partMatrix(level);
        int flags=partFlags(level);
        float facing=partFacing(part,matrix(root),flags);
        if(facing>0.0f && testPartSq<vehicleRangeSq && !(flags&0x800) && clumpPitch<0.2f)return level;
        if(!enqueueLevel(level,vehicleRangeSq+facing,0))drawDefaultLevel(level);
    }
    return level;
}

Level* queueClosePart(Level* level)
{
    if(vehicleRangeSq<closePartSq){
        Frame* root=parent(level);
        const Matrix* part=partMatrix(level);
        int flags=partFlags(level);
        float facing=partFacing(part,matrix(root),flags);
        if(testPartSq<vehicleRangeSq && !(flags&0x800) && clumpPitch<0.2f){
            if(facing>0.0f && ((flags&0x100) || facing*facing>vehicleRangeSq*0.1f))return level;
        }
        if(!enqueueLevel(level,vehicleRangeSq+facing,0))drawDefaultLevel(level);
    }
    return level;
}

Level* drawFarPart(Level* level)
{
    if(farPartSq>vehicleRangeSq){
        Frame* root=parent(level);
        int flags=partFlags(level);
        if(testPartSq<vehicleRangeSq && !(flags&0x800) && clumpPitch<0.2f){
            const Matrix* part=partMatrix(level);
            float facing=partFacing(part,matrix(root),flags);
            if(facing>0.0f && ((flags&0x100) || facing*facing>vehicleRangeSq*0.1f))return level;
        }
        drawDefaultLevel(level);
    }
    return level;
}

Level* queueFarPart(Level* level)
{
    if(farPartSq>vehicleRangeSq){
        Frame* root=parent(level);
        const Matrix* part=partMatrix(level);
        int flags=partFlags(level);
        float facing=partFacing(part,matrix(root),flags);
        if(testPartSq<vehicleRangeSq && !(flags&0x800) && clumpPitch<0.2f){
            if(facing>0.0f && ((flags&0x100) || facing*facing>vehicleRangeSq*0.1f))return level;
        }
        if(flags&0x40){
            if(!enqueueLevel(level,vehicleRangeSq,0))drawDefaultLevel(level);
            return level;
        }else if(!enqueueLevel(level,vehicleRangeSq+facing,0))drawDefaultLevel(level);
    }
    return level;
}

Level* drawMidPart(Level* level)
{
    if(vehicleRangeSq>=closePartSq && vehicleRangeSq<farPartSq){
        Frame* root=parent(level);
        if(vehicleRangeSq>testPartSq && !(partFlags(level)&0x800) && clumpPitch<0.2f){
            const Matrix* part=partMatrix(level);
            const Matrix* world=matrix(root);
            if(partFacing(part,world,partFlags(level))>0.0f)return level;
        }
        drawDefaultLevel(level);
    }
    return level;
}

Level* drawClosePart(Level* level)
{
    if(vehicleRangeSq<closePartSq){
        Frame* root=parent(level);
        if(vehicleRangeSq>testPartSq && !(partFlags(level)&0x800) && clumpPitch<0.2f){
            const Matrix* part=partMatrix(level);
            const Matrix* world=matrix(root);
            if(partFacing(part,world,partFlags(level))>0.0f)return level;
        }
        drawDefaultLevel(level);
    }
    return level;
}

Level* drawDistantPart(Level* level)
{
    if(vehicleRangeSq>=farPartSq)drawDefaultLevel(level);
    return level;
}

Level* drawNearWhole(Level* level)
{
    if(vehicleRangeSq<nearPartSq)drawDefaultLevel(level);
    return level;
}

Level* drawFarWhole(Level* level)
{
    if(vehicleRangeSq<farPartSq)drawDefaultLevel(level);
    return level;
}

static inline Level* applyFadeDistantPart(Level* level)
{
    if(vehicleRangeSq>=nearPartSq)drawAlphaLevel(level,readWord_0894530c(reinterpret_cast<U*>(level->state[0])));
    return level;
}

Level* fadeDistantPart(Level* level)
{
    return applyFadeDistantPart(level);
}

Level* fadeNearWhole(Level* level)
{
    return applyFadeDistantPart(level);
}


Level* fadeFarWhole(Level* level)
{
    if(vehicleRangeSq>=farPartSq)drawAlphaLevel(level,readWord_0894530c(reinterpret_cast<U*>(level->state[0])));
    return level;
}

Level* fadeRoot(Level* level)
{
    Header* clump=reinterpret_cast<Header*>(level->state[0]);
    float distance=frameDistanceSquared(static_cast<Frame*>(clump->frame));
    if(distance<alphaRangeSq)
        drawAlphaLevel(level,readWord_0894530c(reinterpret_cast<U*>(clump)));
    return level;
}

float pointDistanceSquared(const Vec* point)
{
    Vec delta;
    difference(delta,*point,*eyePoint);
    return dot(delta,delta);
}

void setPartRender(Level* level,Level* (*render)(Level*))
{
    if(!render)render=drawDefaultLevel;
    level->draw=render?render:drawDefaultLevel;
}
}
}
