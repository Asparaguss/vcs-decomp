#include "archive.hpp"
namespace vcs { namespace archive {
extern "C" {

void attachArchive(Manager* manager){
    archiveManager=manager;
    startArchive(manager);
}
void detachArchive(){stopArchive(archiveManager);}

void requestInitialPedestrians(){
    requestById(14,1,&initialPed);
    requestById(8,1,&initialPed);
    requestById(35,1,&initialPed);
}
void requestInitialWeapons(){
    requestById(334,1,&initialWep);
    requestById(364,1,&initialWep);
    requestById(345,1,&initialWep);
}

void resetVehicles(){requestBaseVehicle(archiveManager);}
void unlockArchive(){clearArchiveLock(archiveManager);}
void lockArchive(){setArchiveLock(archiveManager);}
bool streamLocked(){return isArchiveLocked(archiveManager);}
void cancelIdleReads(){cancelUnprotected(archiveManager);}
void requestById(int id,U flags,const char* label){requestImage(archiveManager,id,flags,label);}
void requestModel(int id,const char* label){requestImage(archiveManager,id,0,label);}
void setStreamTag(int id,U tag){entryAt(archiveManager,id)->tag=tag;}
void requestNamedModel(int id,const char* name,U flags){dispatchNamedImage(archiveManager,id,name,flags);}
void requestSpecialModel(int slot,const char* name,U flags){dispatchNamedImage(archiveManager,slot+15,name,flags);}

// Use the same manager for translation and dispatch, even if a callee
// changes which manager the public entry points use.
void requestAnimation(int index,U flags){
    Manager* m=archiveManager;
    requestImage(m,animationId(m,index),flags,0);
}
void requestTexture(int index,U flags){
    Manager* m=archiveManager;
    requestImage(m,textureId(m,index),flags,0);
}
void requestBank(int slot,U flags){
    Manager* m=archiveManager;
    requestImage(m,collisionImageId(m,slot),flags,0);
}

void removeArchiveEntry(int id){releaseArchiveImage(archiveManager,id);}
void removeTexture(int index){
    Manager* m=archiveManager;
    releaseArchiveImage(m,textureId(m,index));
}
void removeAnimation(int index){
    Manager* m=archiveManager;
    releaseArchiveImage(m,animationId(m,index));
}
int pendingReadCount(){return countLinks(&archiveManager->pending);}
void removeHighModels(){purgeHighModels(archiveManager);}
int bankStreamId(int slot){return collisionImageId(archiveManager,slot);}
int textureStreamId(int index){return textureId(archiveManager,index);}
int animationStreamId(int index){return animationId(archiveManager,index);}
Byte archiveContains(int id){return hasImage(archiveManager,id);}
void enterArea(const Vec* position){enterArchiveArea(archiveManager,position);}
void loadCollisionHere(const Vec* position){loadAreaCollision(archiveManager,position);}
void clearDistantEntities(const Vec* position){clearDistantGrid(archiveManager,position);}
void updateStreaming(){updateArchive(archiveManager);}
void pollStreaming(){processImages(archiveManager,0,0);}
void drainStreaming(int urgentOnly){processImages(archiveManager,1,Byte(urgentOnly));}
void purgeStreaming(){purgeIdleImages(archiveManager);}
void requestPedestrians(const Vec* position){schedulePeds(archiveManager,position);}
void clearStreamingZone(){clearZone(archiveManager);}
int archiveEntryCount(){return archiveManager->total;}
bool streamReady(int id){return imageReady(archiveManager,id);}
bool animationReady(int index){return imageReady(archiveManager,animationStreamId(index));}
bool specialModelReady(int slot){return imageReady(archiveManager,slot+15);}
U streamFlags(int id){return entryAt(archiveManager,id)->flags;}
void setStreamFlags(int id,U flags){entryAt(archiveManager,id)->flags=flags;}
U streamBankFlags(int slot){return streamFlags(bankStreamId(slot));}
void releaseStreamId(int id){releasePriority(archiveManager,id);}
void releaseModelTexture(int id){releaseTexturePriority(archiveManager,id);}
void releaseMissionModel(int id){endMissionUse(archiveManager,id);}
void releaseAmbientModel(int id){endAmbientUse(archiveManager,id);}

// Both animation entry points dispatch to the same manager operation.
void releaseMissionAnimation(int index){endMissionUse(archiveManager,animationStreamId(index));}
void releaseAnimationReference(int index){endMissionUse(archiveManager,animationStreamId(index));}
void releaseMissionSpecial(int slot){endMissionUse(archiveManager,slot+15);}
void releaseAmbientSpecial(int slot){endAmbientUse(archiveManager,slot+15);}
int evictVehicle(){return rotateVehicle(archiveManager);}
int vehicleSlot(int index){return vehicleAt(archiveManager,index);}
int evictPed(){return evictPedestrian(archiveManager);}
void reserveStreaming(U bytes){reserveImageSpace(archiveManager,bytes);}
void archiveIntention(){archiveNoop(archiveManager);}
void enableArchive(Byte state){archiveManager->enabled=state;}
void archiveLog(const char*,...){}
}
} }
