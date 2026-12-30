#include "scene_heap.hpp"
namespace clean_world_owner {
inline Listener* current(Handle* h){return h->p;}
extern "C" void activateSceneHeap(Heap* heap,Byte restore){
    Byte* first;
    U bytes;
    if(getSceneMemory(0,&first,&bytes))return;
    initPartition(heap,first,bytes,0);
    heap->active=1;
    heap->pending=0;
    Handle* h=heap->listeners.first;
    if(h!=heap->listeners.end)do{
        if(restore)current(h)->notify(3);
        else current(h)->notify(0);
    }while(++h!=heap->listeners.end);
}
extern "C" void deactivateSceneHeap(Heap* heap,Byte save){
    syncImages();
    Handle* h=heap->listeners.first;
    if(h!=heap->listeners.end)do{
        if(save)current(h)->notify(2);
        else current(h)->notify(1);
    }while(++h!=heap->listeners.end);
    heap->active=0;
    clearRegion(heap);
    releaseSceneMemory(0);
}
}
