#pragma once
#include "../radar_lists/cursor.hpp"
#include "../radar/sprite.hpp"
using clean_mesh::Cursor;
using clean_mesh::geDisplay;
using clean_radar::Vertex;
using clean_radar::Tint;
typedef unsigned char Byte;
typedef unsigned int Word;
typedef unsigned short Index;
struct TextureSize {Byte prefix[10];signed char widthShift,heightShift;};
struct Point3 {float x,y,z;};
struct Row {float x,y,z,w;};
struct Matrix {Row right,up,at,pos;};
struct ImmediateVertex {float u,v;Word rgba;float x,y,z;};
typedef char sizes[sizeof(Vertex)==16 && sizeof(ImmediateVertex)==24 && sizeof(Matrix)==64 && sizeof(Point3)==12 ? 1 : -1];
extern "C" {
Word readWord_08b21418();
void* copyList(void*,const void*,Word);
extern ImmediateVertex* immediateVertices;
extern Word immediateCount,immediateFormat;
extern Matrix immediateMatrix;
extern Point3 immediateShift;
void writeImmediateMatrix(Cursor*,int,const Matrix*);
void setImmediateMatrix(Matrix*,const Matrix*);
ImmediateVertex* offsetVertices(ImmediateVertex*,const ImmediateVertex*,Word,const Point3*);
}
enum Command { VertexAddress=1,IndexAddress=2,Primitive=4,Base=16,VertexType=18,WorldStart=58,WorldData=59 };
static inline void writeWord(Cursor* c,Word op,Word argument){
    *c->current=(op<<24)|argument;
    ++c->current;
}
static inline void setAddress(Cursor* c,Word op,const void* pointer){
    if(pointer){
        Word address=Word(pointer);
        c->base=(address>>8)&0xf0000;
        writeWord(c,Base,c->base);
        writeWord(c,op,address&0xffffff);
    }
}
static inline void* reserveSpace(Word size){
    Word* top=(Word*)((Word(geDisplay.top)-size)&~15u);
    geDisplay.top=top;
    return top;
}
static inline Index* stageIndices(Index* indices,int n){
    Index* data=(Index*)reserveSpace(n*sizeof(Index));
    copyList(data,indices,n*sizeof(Index));
    return data;
}
static inline int draw(Word primitive,Word type,int count,Index* idx,void* data){
    writeWord(&geDisplay,VertexType,type);
    setAddress(&geDisplay,IndexAddress,idx);
    setAddress(&geDisplay,VertexAddress,data);
    *geDisplay.current=(Word(Primitive)<<24)|(primitive<<16)|count;
    ++geDisplay.current;
    return 1;
}
static inline void setWorld(){
    writeWord(&geDisplay,WorldStart,0);
    writeImmediateMatrix(&geDisplay,WorldData,&immediateMatrix);
}
static inline void offsetWorld(){
    immediateMatrix.pos.x+=immediateShift.x;
    immediateMatrix.pos.y+=immediateShift.y;
    immediateMatrix.pos.z+=immediateShift.z;
}
