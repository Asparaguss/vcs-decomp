#include "../memory/allocator.hpp"
#include "../pressure/entity.hpp"
namespace clean_buffers {
using clean_heap::Byte;
using clean_heap::Heap;
using clean_heap::U;
using clean_heap::mainHeap;

using clean_pressure::Model;

struct DisplayMemory {
    int refs;
    DisplayMemory* next[2];
    U signature;
};
typedef char validLayout[sizeof(Model)==40 && sizeof(DisplayMemory)==16 ? 1 : -1];

extern "C" {
extern Heap collisionHeap;
extern int showIndex;
extern volatile Byte listBusy[2];
extern int slotCount[2],displaySlots[2][16];
extern Model* drawResources[2];
extern DisplayMemory* displayMemory[2];
void* allocateImage(Heap*,U);
void releaseImage(Heap*,Byte*);
void setMovable(Heap*,void*,bool);
void pinSlot(int);
void unpinSlot(int);
void retainSlot(int);
void releaseSlot(int);
int slotRefs(int);
int findTextureSlot(const char*);
int addTextureSlot(const char*);
void retainModelTexture(Model*);
void resetModelTexture(Model*);

void retainDrawResource(Model* r)
{
    ++r->references;
    retainModelTexture(r);
}

void releaseDrawResource(Model* r)
{
    if(r->references>0){
        --r->references;
        resetModelTexture(r);
    }
}

int modelDictionaryReferences(Model* r){return slotRefs(r->texture);}

void setModelTexture(Model* r,const char* name)
{
    r->texture=findTextureSlot(name);
    if(r->texture==-1)r->texture=addTextureSlot(name);
}

void clearModelTexture(Model* r){r->texture=-1;}

void retainModelTexture(Model* r){if(r->texture!=-1)retainSlot(r->texture);}

void pinResourceSlot(Model* r){pinSlot(r->texture);}

void resetModelTexture(Model* r){if(r->texture!=-1)releaseSlot(r->texture);}

void unpinResourceSlot(Model* r){unpinSlot(r->texture);}

void* allocateDisplayMemory(U size)
{
    DisplayMemory* m=static_cast<DisplayMemory*>(allocateImage(&mainHeap,size+sizeof(DisplayMemory)));
    m->refs=1;
    m->next[0]=0;
    m->next[1]=0;
    m->signature=0xf00d51de;
    return m+1;
}

void releaseDisplayMemory(void* data)
{
    DisplayMemory* m=static_cast<DisplayMemory*>(data)-1;
    if(--m->refs==0)releaseImage(&mainHeap,reinterpret_cast<Byte*>(m));
}

void holdDisplayMemory(void* data)
{
    DisplayMemory* m=static_cast<DisplayMemory*>(data)-1;
    if(!m->next[showIndex]){
        ++m->refs;
        m->next[showIndex]=displayMemory[showIndex];
        displayMemory[showIndex]=m;
    }
}

void holdDrawResource(Model* r)
{
    if(r->image && !r->next[showIndex]){
        retainDrawResource(r);
        pinResourceSlot(r);
        r->next[showIndex]=drawResources[showIndex];
        drawResources[showIndex]=r;
        setMovable(&collisionHeap,r->image,false);
    }
}

void holdDisplaySlot(int slot)
{
    displaySlots[showIndex][slotCount[showIndex]++]=slot;
    pinSlot(slot);
}

void flushGraphics()
{
    for(int i=0;i<2;++i){
        if(!listBusy[i]){
            Model* r=drawResources[i];
            while(r!=reinterpret_cast<Model*>(-1)){
                Model* next=r->next[i];
                r->next[i]=0;
                // The completion path reloads the payload after the non-null test.
                if(!r->next[i^1] && r->image)setMovable(&collisionHeap,static_cast<volatile Model*>(r)->image,true);
                releaseDrawResource(r);
                unpinResourceSlot(r);
                r=next;
            }
            drawResources[i]=reinterpret_cast<Model*>(-1);
            DisplayMemory* m=displayMemory[i];
            while(m!=reinterpret_cast<DisplayMemory*>(-1)){
                DisplayMemory* next=m->next[i];
                m->next[i]=0;
                if(--m->refs==0)releaseImage(&mainHeap,reinterpret_cast<Byte*>(m));
                m=next;
            }
            displayMemory[i]=reinterpret_cast<DisplayMemory*>(-1);
            for(int j=0;j<slotCount[i];++j)unpinSlot(displaySlots[i][j]);
            slotCount[i]=0;
        }
    }
}
}
}
