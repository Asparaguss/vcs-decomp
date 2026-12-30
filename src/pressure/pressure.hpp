#ifndef VCS_ARCHIVE_PRESSURE_HPP
#define VCS_ARCHIVE_PRESSURE_HPP
#include "../archive/archive.hpp"
#include "entity.hpp"
#include "../player/player.hpp"
namespace clean_slots { struct World; }
namespace clean_images {struct Image;}
namespace clean_pressure {
using clean_slots::World;
using vcs::archive::Manager;
using vcs::archive::Entry;
using vcs::archive::Pending;
using vcs::archive::Link;
using vcs::archive::Heap;
using clean_heap::largestSpace;
using vcs::clean_collision::collisionHeap;
using vcs::clean_collision::modelCount;
using clean_player::Wanted;
typedef clean_player::Entity Player;
using clean_player::playerState;
struct Item {Entity* object; Item* previous;Item* next;};
typedef char validLayout[sizeof(Entity)==0x60 && sizeof(Model)==0x28 &&
    sizeof(Entry)==20 && sizeof(Pending)==20 && sizeof(Manager)==0xbc ? 1 : -1];
extern "C" {
extern Byte D_08bb3e08,D_08bb3b81;
extern World* sceneManager;
void initSceneManager();
void updateWorld(World*);
void requestVehicleSet(Manager*);
void requestPedSet(Manager*);
void requestAmbient(Manager*);
bool processImages(Manager*,Byte,Byte);
void clearEntityGrid(Manager*);
void endMissionUse(Manager*,int);
void endAmbientUse(Manager*,int);
int evictVehicle();
bool imageReady(Manager*,int);
void releaseArchiveImage(Manager*,int);
Entry* entryAt(Manager*,int);
int textureIndex(Manager*,int);
int dictionaryReferences(int);
int collisionIndex(Manager*,int);
int specialSphere(Entity*);
void collectSpace(U,int);
void flushGraphics();
bool evictUnused(Manager*,U);
void spatialFallback(Manager*,U);
void cancelRead(U);
void cancelUnprotected(Manager*);
void purgeHighModels(Manager*);
int pendingTexture(Manager*,int);
int pendingAnimation(Manager*,int);
void updateArchive(Manager*);
void stopArchive(Manager*);
void purgeIdleImages(Manager*);
void reserveImageSpace(Manager*,U);
int scanAroundPlayer(Manager*,Item**,U);
int scanOutsideView(Manager*,Item**,U);
}
}
#endif
