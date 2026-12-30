#include "../radar_lists/cursor.hpp"

namespace clean_display {
using clean_mesh::Cursor;
using clean_mesh::Word;
enum StripCommand {VertexAddress=1,Primitive=4,Base=16,VertexType=18,ClearMode=211};
static inline void emit(Cursor* list,Word command,Word value)
{
    *list->current=(command<<24)|value;
    ++list->current;
}
static inline void send(Cursor* list,Word packed){*list->current=packed;++list->current;}
static inline void setVertexAddress(Cursor* list,const void* pointer)
{
    if(pointer){
        Word addr=Word(pointer);
        list->base=(addr>>8)&0xf0000;
        emit(list,Base,list->base);
        emit(list,VertexAddress,addr&0xffffff);
    }
}
static inline void* reserve(Cursor* list,Word bytes)
{
    list->top=(Word*)((Word(list->top)-bytes)&~3u);
    return list->top;
}
extern "C" {
extern int displayWidth,displayHeight;

void clearBuffers(Cursor* list,bool color,bool stencil,bool depth,Word rgba,Word z)
{
    send(list,((depth<<10)|(color<<8))|((Word(ClearMode)<<24)|1)|(stencil<<9));
    // Clear sprites use 64-pixel strips and six words per vertex pair.
    int count=displayWidth+63;
    count/=64;
    Word* vertices=(Word*)reserve(list,count*24);
    emit(list,VertexType,0x80011c);
    int n=count*2;
    setVertexAddress(list,vertices);
    send(list,((Word(Primitive)<<24)|(6<<16))|n);
    emit(list,ClearMode,0);
    int x=0;
    int width=displayWidth;
    int height=displayHeight;
    while(x<width){
        *vertices++=rgba;
        *vertices++=x;
        *vertices++=z;
        x+=64;
        if(x>width)x=width;
        *vertices++=rgba;
        *vertices++=(height<<16)|x;
        *vertices++=z;
    }
}

void drawScaledStrips(Cursor* list,int x0,int y0,int u0,int v0,
                      int x1,int y1,int u1,int v1,int z)
{
    // Each sprite covers up to 32 texels. The caller supplies u1 > u0.
    int count=(u1-u0+31)/32;
    int n=count*2;
    short* vertices=(short*)reserve(list,count*20);
    emit(list,VertexType,0x800102);
    setVertexAddress(list,vertices);
    send(list,((Word(Primitive)<<24)|(6<<16))|n);
    int step=(x1-x0)*32/(u1-u0);
    int u=u0;
    Word x=x0; // Packed output wraps to 16 bits, including negative screen positions.
    while(u<u1){
        *vertices++=u;
        *vertices++=v0;
        *vertices++=x;
        *vertices++=y0;
        *vertices++=z;
        u+=32;
        x+=step;
        if(u>=u1){
            u=u1;
            x=x1;
        }
        *vertices++=u;
        *vertices++=v1;
        *vertices++=x;
        *vertices++=y1;
        *vertices++=z;
    }
}
}
}
