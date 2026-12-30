#ifndef VCS_WINDOW_PREPARE_HPP
#define VCS_WINDOW_PREPARE_HPP
#include "../slots/slots.hpp"
#include "../memory/allocator.hpp"
#include "../scene_heap/scene_heap.hpp"
namespace clean_slots {
using clean_world_owner::activateSceneHeap;
struct ScenePosition {float x,y,z,w;};
using clean_heap::mainHeap;
extern "C" {
extern int collisionArea;
extern const char streamEventName[],streamSemaphoreName;
void* allocateImage(Heap*,U);
U newEventFlag(const char*,U,U,void*);
U newSemaphore(const char*,U,int,int,void*);
void streamArea(World*,int,int);
int groupReady(World*,int,int);
void promoteSector(World*);
int cellReady(World*,int,int);
void allocateWorldRegion(World*);
void updateSceneArea(World*,const ScenePosition*);
}
}
#endif
