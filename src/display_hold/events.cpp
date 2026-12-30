#include "../scene_heap/scene_heap.hpp"
namespace clean_buffers {
using clean_heap::Byte;
using clean_heap::U;
using clean_slots::World;
using clean_slots::ageSlots;
using clean_slots::workerThread;
using clean_slots::sceneHeap;
using clean_world_owner::activateSceneHeap;
using clean_world_owner::deactivateSceneHeap;
struct Receiver;

extern "C" {
extern Receiver eventReceiver;
extern World* sceneManager;
extern Byte* videoBase;
extern Byte* listBuffers[2];
extern U drawOffset[2],overlayOffset;
extern Byte displayPaused,displayPowerLock,ioWaitFlag,drawWake;
extern volatile Byte listBusy[2];
extern Byte queueStarted;
extern int finishedIndex,drawReturned,showIndex;
extern volatile int displayPending;
extern int graphicsCallback,bufferStride,pixelFormat,eventThread;
void initSceneManager();
void setEventPause(Receiver*);
int refreshEventThread(int);
int sceKernelPowerLock(int);
int sceKernelPowerUnlock(int);
int sceDisplaySetFrameBuf(void*,int,int,int);
int sceGeDrawSync(int);
int sceDisplayWaitVblankStart();
int sceGeUnsetCallback(int);
int setDisplayInterrupt(int,int(*)(int,void*),void*);
void delayThread(U);

typedef unsigned long long Wide;
Wide sceKernelGetSystemTimeWide();
int sceKernelSysClock2USecWide(Wide,U*,U*);
void swapViewBuffer();
void beginViewBuffer();
void flushGraphics();
static inline float seconds()
{
    U whole,micro;
    sceKernelSysClock2USecWide(sceKernelGetSystemTimeWide(),&whole,&micro);
    return int(micro)*0.000001f+int(whole);
}
static inline float waitForDisplay()
{
    float before=seconds();
    if(sceGeDrawSync(1))delayThread(500);
    else sceDisplayWaitVblankStart();
    return seconds()-before;
}

void resetListBuffers()
{
    listBuffers[0]=videoBase;
    listBuffers[1]=videoBase+0x44000;
}

void stopDisplayCallback()
{
    while(displayPending || sceGeDrawSync(1)){
        sceDisplayWaitVblankStart();
        if(sceGeDrawSync(1))delayThread(500);
    }
    sceDisplayWaitVblankStart();
    setDisplayInterrupt(15,0,0);
    sceGeUnsetCallback(graphicsCallback);
    graphicsCallback=-1;
}

int readDeferred(){return showIndex!=-1;}

void lockDisplayPower()
{
    sceKernelPowerLock(0);
    displayPowerLock=1;
}

void unlockDisplayPower()
{
    sceKernelPowerUnlock(0);
    displayPowerLock=0;
}

int serviceEvents()
{
    int paused=0;
    if(workerThread() && static_cast<clean_world_owner::Heap&>(sceneHeap).active){
        clean_world_owner::Heap* heap=static_cast<clean_world_owner::Heap*>(&sceneHeap);
        paused=1;
        ioWaitFlag=1;
        while(sceDisplaySetFrameBuf(0,0,3,1))delayThread(50);
        setEventPause(&eventReceiver);
        deactivateSceneHeap(heap,1);
        while(workerThread()){
            delayThread(1000);
            refreshEventThread(eventThread);
        }
        activateSceneHeap(heap,1);
        resetListBuffers();
        if(displayPaused)sceDisplaySetFrameBuf(videoBase+overlayOffset,512,3,1);
    }
    return paused;
}

void finishViewBuffer(int id,void*)
{
    finishedIndex=id;
    if(id!=-1){
        drawReturned=1;
        listBusy[id]=0;
        if(!sceneManager)initSceneManager();
        ageSlots(sceneManager);
        if(workerThread())sceDisplaySetFrameBuf(0,0,pixelFormat,1);
        else if(!displayPaused)sceDisplaySetFrameBuf(videoBase+drawOffset[finishedIndex],bufferStride,pixelFormat,1);
        finishedIndex=-1;
        drawWake=0;
    }
}

void syncImages()
{
    int open=readDeferred();
    if(open)swapViewBuffer();
    while(queueStarted || listBusy[0] || listBusy[1])waitForDisplay();
    flushGraphics();
    if(open)beginViewBuffer();
}
}
}
