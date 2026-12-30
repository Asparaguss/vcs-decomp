#ifndef CLEAN_SCENE_HEAP_HPP
#define CLEAN_SCENE_HEAP_HPP
#include "../world_owner/world_owner.hpp"
namespace clean_world_owner {
using clean_heap::initPartition;
using clean_heap::clearRegion;
using clean_slots::syncImages;
extern "C" {
int getSceneMemory(int,Byte**,U*);
int releaseSceneMemory(int);
void activateSceneHeap(Heap*,Byte);
void deactivateSceneHeap(Heap*,Byte);
}
}
#endif
