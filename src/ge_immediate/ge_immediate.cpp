#include "ge_immediate.hpp"
extern "C" void spriteTexels(Vertex* vertices,int count){
    const TextureSize* format=(const TextureSize*)readWord_08b21418();
    Vertex* v=vertices;
    if(format){
        // Bound textures supply legal dimensions. The native shift fields are six bits.
        float w=float(1<<(format->widthShift&63));
        float h=float(1<<(format->heightShift&63));
        while(count){
            float u=float(v->u)*(1.f/32768.f);
            v->u=Index(int(w*u));
            float t=float(v->v)*(1.f/32768.f);
            v->v=Index(int(h*t));
            --count;
            ++v;
        }
    }
}

extern "C" void setImmediateMatrix(Matrix* m,const Matrix* source){
    if(source){
        m->right.x=source->right.x;m->right.y=source->right.y;m->right.z=source->right.z;m->right.w=0;
        m->up.x=source->up.x;m->up.y=source->up.y;m->up.z=source->up.z;m->up.w=0;
        m->at.x=source->at.x;m->at.y=source->at.y;m->at.z=source->at.z;m->at.w=0;
        m->pos.x=source->pos.x;m->pos.y=source->pos.y;m->pos.z=source->pos.z;m->pos.w=1;
    }else{
        m->right.x=1;m->right.y=0;m->right.z=0;m->right.w=0;
        m->up.x=0;m->up.y=1;m->up.z=0;m->up.w=0;
        m->at.x=0;m->at.y=0;m->at.z=1;m->at.w=0;
        m->pos.x=0;m->pos.y=0;m->pos.z=0;m->pos.w=1;
    }
}

extern "C" ImmediateVertex* offsetVertices(ImmediateVertex* dst,const ImmediateVertex* src,Word count,const Point3* offset){
    copyList(dst,src,count*sizeof(ImmediateVertex));
    ImmediateVertex* p=dst;
    for(Word i=0;i<count;++i){
        p->x+=offset->x;
        p->y+=offset->y;
        p->z+=offset->z;
        ++p;
    }
    return dst;
}

extern "C" ImmediateVertex* prepareImmediate(const ImmediateVertex* src,Word count,const Matrix* source){
    // A null transform moves the positions instead of the matrix.
    if(!count)return 0;
    ImmediateVertex* data=(ImmediateVertex*)reserveSpace(count*sizeof(ImmediateVertex));
    immediateVertices=data;
    if(source)copyList(data,src,count*sizeof(ImmediateVertex));
    else offsetVertices(data,src,count,&immediateShift);
    setImmediateMatrix(&immediateMatrix,source);
    if(source)offsetWorld();
    immediateFormat=0x19f;
    immediateCount=count;
    return immediateVertices;
}

extern "C" int endImmediate(){
    immediateVertices=0;
    immediateCount=0;
    return 1;
}

extern "C" int drawImmediateIndexed(int primitive,Index* indices,int count){
    if(!immediateVertices)return 0;
    setWorld();
    Index* idx=stageIndices(indices,count);
    return draw(primitive,immediateFormat|0x1000,count,idx,immediateVertices);
}

extern "C" int changeImmediateFormat(const Matrix* source,Word type){
    setImmediateMatrix(&immediateMatrix,source);
    offsetWorld();
    if(type){immediateFormat=type;goto done;}
    immediateFormat=0x19f;
done:
    return 1;
}
