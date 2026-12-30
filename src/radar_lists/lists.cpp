#include "cursor.hpp"
#include "../scene_heap/scene_heap.hpp"
namespace clean_mesh {

using clean_heap::Heap;
using clean_world_owner::activateSceneHeap;
extern "C" {
    extern Heap sceneHeap;
    void* allocateImage(Heap*,Word);
    void* copyList(void*,const void*,Word);
    Cursor* openCursor(Cursor*,Word*,int);
}
enum Command { VertexAddress=1,IndexAddress=2,Primitive=4,Return=11,Base=16,VertexType=18 };
inline void writeWord(Cursor* c,Word op,Word argument) {
    *c->current=(op<<24)|argument;
    ++c->current;
}
inline void setAddress(Cursor* c,Word op,const void* pointer) {
    if(pointer) {
        Word address=Word(pointer);
        c->base=(address>>8)&0xf0000;
        writeWord(c,Base,c->base);
        writeWord(c,op,address&0xffffff);
    }
}
inline Heap* getHeap() {
    while(!static_cast<clean_world_owner::Heap&>(sceneHeap).active)activateSceneHeap(static_cast<clean_world_owner::Heap*>(&sceneHeap),0);
    return &sceneHeap;
}
inline void send(Word packed){*geDisplay.current=packed;++geDisplay.current;}
inline Word packet(Word op,const void* pointer){return (op<<24)|(Word(pointer)&0xffffff);}

// 088178a0. Record one GE strip per buffer, copy just the emitted commands,
// then append RET in the heap allocation. The source stream stays advanced.
// The scene heap activates on demand. The original caller requires success.
extern "C" void buildGridLists(Grid* m) {
    for(int k=0;k<2;++k) {
        Heap* heap=getHeap();
        Word* start=geDisplay.current;
        writeWord(&geDisplay,VertexType,0x11e1);
        Half* idx=m->indices;
        Vertex* p=m->points[k];
        if(idx) {
            geDisplay.base=(Word(idx)>>8)&0xf0000;
            writeWord(&geDisplay,Base,geDisplay.base);
            Word indexPacket=packet(IndexAddress,m->indices);
            send(indexPacket);
        }
        setAddress(&geDisplay,VertexAddress,p);
        writeWord(&geDisplay,Primitive,(4<<16)|544);
        m->bytes=(Byte*)geDisplay.current-(Byte*)start;
        m->commands[k]=(Word*)allocateImage(heap,m->bytes+4);
        copyList(m->commands[k],start,m->bytes);
        Cursor end;
        openCursor(&end,(Word*)((Byte*)m->commands[k]+m->bytes),4);
        writeWord(&end,Return,0);
        m->bytes+=4;
    }
}
}
