#ifndef VCS_US_IMAGE_ARCHIVE_HPP
#define VCS_US_IMAGE_ARCHIVE_HPP

#include "../collision/collision_exact.hpp"
#include "../stream_index/index.hpp"
namespace vcs { namespace archive {
typedef unsigned U;
typedef unsigned char Byte;
typedef clean_collision::Vec Vec;
typedef clean_collision::Heap Heap;
struct Link { Link *next,*previous; };
struct Entry {
    Link link;
    Byte status,flags;
    unsigned short tag;
    U sector;
    int sectors;
};
extern "C" void deletePending(void*);
struct PendingLink : Link {
    ~PendingLink(){
        if(next){
            next->previous=previous;
            previous->next=next;
            next=0;
        }
    }
};
struct Pending {
    PendingLink link;
    int id;
    void* image;
    U ticket;
    ~Pending();
    void operator delete(void* p){deletePending(p);}
};

// The texture, collision and animation bases delimit one shared ID space.
// The two list heads are sentinels. An image can be present in the archive
// before it has a resident allocation.
struct Manager {
    bool locked;
    Byte spare[3];
    U used;
    int textures,collisions,animations,total;
    int count,limit,slots[20],cursor;
    int pedCount,zone;
    Byte scheduled[16];
    U active,other,file;
    Entry* entries;
    Link idle,pending;
    clean_index::Archive extra;
    Byte enabled,processing,pad[2];
};
struct ModelObject { Byte type,prefix[39]; short id; };
typedef char validLayout[sizeof(Manager)==188 && sizeof(Entry)==20 &&
                         sizeof(Pending)==20 && sizeof(Link)==8 ? 1 : -1];

extern "C" {
extern Manager* archiveManager;
ModelObject* markModelObject(ModelObject*,int);
extern const char initialPed,initialWep;
extern char archivePath[];
extern const char archiveFormat[],platformName[];
U countLinks(const Link*);
Pending* makePending(Pending*,int,U);

void cancelRead(U);
U openReadChannel(const char*);
void* allocateImage(Heap*,U);
void setMovable(Heap*,void*,bool);

clean_index::Archive* archiveExtra(Manager*);
void startArchive(Manager*);
void stopArchive(Manager*);
void requestBaseVehicle(Manager*);
void clearArchiveLock(Manager*);
void setArchiveLock(Manager*);
bool isArchiveLocked(Manager*);
Entry* entryAt(Manager*,int);
void adjustImageCharge(Manager*,int,int);
Byte hasImage(Manager*,int);
bool imageReady(Manager*,int);
void cancelUnprotected(Manager*);
void requestImage(Manager*,int,U,const char*);
void releaseArchiveImage(Manager*,int);
void purgeHighModels(Manager*);
void purgeIdleImages(Manager*);
bool processImages(Manager*,Byte,Byte);
void enterArchiveArea(Manager*,const Vec*);
void loadAreaCollision(Manager*,const Vec*);
void clearEntityGrid(Manager*);
void endMissionUse(Manager*,int);
void endAmbientUse(Manager*,int);
int evictPedestrian(Manager*);
void clearZone(Manager*);
void clearDistantGrid(Manager*,const Vec*);
int rotateVehicle(Manager*);
int vehicleAt(Manager*,int);
void releasePriority(Manager*,int);
void releaseTexturePriority(Manager*,int);
void reserveImageSpace(Manager*,U);
int collisionImageId(Manager*,int);
int textureId(Manager*,int);
int animationId(Manager*,int);
int collisionIndex(Manager*,int);
int textureIndex(Manager*,int);
int animationIndex(Manager*,int);
void archiveNoop(Manager*);
void updateArchive(Manager*);
void dispatchNamedImage(Manager*,int,const char*,U);
void schedulePeds(Manager*,const Vec*);
void requestById(int,U,const char*);
int textureStreamId(int);
int animationStreamId(int);
U streamFlags(int);
}
} }
#endif
