#include "../session_clock/model_ids.hpp"
#pragma once
#include "../session_clock/session.hpp"
namespace clean_session {
struct Model {Byte pad[16]; Byte type;};
struct Resources {U fields[2]; int count;};
struct Heap;
extern "C" {
extern Resources *service_08bb3434;
extern ModelIds *ferrisModels;
extern Model **models;
extern int modelCount;
extern Byte sessionFlag;
extern Heap collisionHeap,positionHeap;
void createService_08b6572c();
void clearSessionResources(Resources*);
void archiveIntention();
void cancelIdleReads();
int evictVehicle();
int evictPed();
Byte archiveContains(int);
bool streamReady(int);
U streamFlags(int);
void releaseStreamId(int);
void releaseMissionModel(int);
void releaseAmbientModel(int);
void setStreamFlags(int,U);
void dropUnprotectedBanks();
void removeHighModels();
void purgeStreaming();
void compactAll(Heap*);
void rebuildStorage();
void clearStreamingZone();
void requestById(int,U,const char*);
void resetSessionArea(Session*);
void requestInitialPedestrians();
void drainStreaming(int);
void requestInitialWeapons();
void resetVehicles();
void* allocateImage(Heap*,U);
void releaseImage(Heap*,void*);
void purgeSession(Session*);
void preloadSession(Session*);
}
inline Resources* resources() {
    if(!service_08bb3434) createService_08b6572c();
    return service_08bb3434;
}
inline Model* model(int i) {return i<modelCount?models[i]:0;}
inline void preloadCommon(){
    requestInitialPedestrians();
    drainStreaming(0);
    requestInitialWeapons();
    drainStreaming(0);
    resetVehicles();
    drainStreaming(0);
}

}
