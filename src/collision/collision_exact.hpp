#ifndef VCS_CLEAN_COLLISION_HPP
#define VCS_CLEAN_COLLISION_HPP
#include "../memory/allocator.hpp"
namespace vcs { namespace clean_collision {
typedef unsigned char Byte;
struct Vec { float x,y,z,pad; };
struct Sphere { float x,y,z,radius; };
struct Box { Vec low,high; };
struct Rect { float left,top,right,bottom; };
struct Bank { unsigned id; bool active; Byte pad[3]; Rect bounds; Byte rest[44]; void* image; };
struct Pool { Bank* records; const Byte* status; int count; };
struct Collision { Byte prefix[55],slot,rest[24]; };
struct Model { Byte prefix[18]; bool active; Byte pad; Collision* collision; };
struct Directory { int id; Collision* collision; };
using clean_heap::Heap;
struct Entity { Vec axes[3],position; };
// Only the area field at the front of the zone record has been recovered.
struct ZoneMap {int area;};
struct Line;
struct Face { unsigned short corners[3]; Byte material,flags; };
struct Coordinates { float x,y,z; };
struct Contact { Coordinates point; float depth; Coordinates normal; Byte source,piece,target,part; };
struct NameEntry { unsigned key,offset,length; };
struct NameIndex { int count; NameEntry* items; };
struct DirEntry {
    unsigned mode,attributes;
    unsigned long long bytes;
    Byte timestamps[48];
    unsigned location;
    unsigned detail[5];
    char name[256];
    unsigned privateData,dummy;
};
struct OffsetSlot { int fd; unsigned length:31; unsigned streaming:1; };
typedef char CheckDirectory[(sizeof(DirEntry)==352 && sizeof(OffsetSlot)==8)?1:-1];
typedef char CheckLayout[(sizeof(Bank)==72 && sizeof(Vec)==16 && sizeof(NameEntry)==12)?1:-1];
typedef char CheckContact[(sizeof(Contact)==32 && sizeof(Face)==8 && sizeof(Box)==32)?1:-1];
typedef char CheckGuest[(sizeof(void*)==4 && sizeof(Model)==24 && sizeof(Directory)==8)?1:-1];
extern "C" {
extern Pool* collisionPool;
extern Byte collisionFlags;
extern int collisionArea;
extern const ZoneMap* collisionZones;
extern int modelCount;
extern Model** models;
extern Byte escapeStreamLock,collisionPending;
extern Heap collisionHeap;
extern Collision defaultCollision;
extern unsigned bankCleanup,workCleanup;
// The labels below identify the two work arrays by stride. Their concrete
// element types remain provisional. Only address, stride and count are used.
extern Byte rayLines[4][128],rayBoxes[32][144];
extern const char subdirFormat[8],pathFormat[8];
extern unsigned (*pathKey)(const char*);
extern OffsetSlot archiveSlots[16];
extern int slotsReady;
extern const long long archiveStart;
void initDefault(Collision*);
void initLine(void*);
void initBox(void*);
void initOffsetSlot(void*);
void initArray(void*,unsigned,unsigned,void(*)(void*));
void registerCleanup(unsigned*);
int openDirectory(const char*);
int nextEntry(int,DirEntry*);
void closeDirectory(int);
int formatPath(char*,const char*,...);
void copyPath(char*,const char*,unsigned);
char* findChar(const char*,int);
int openStreamingFile(const char*,int,int);
int openPlainFile(const char*,int,int);
long long seekArchive(int,long long,int);
void retainField(void*,int,int);
void forgetField(void*,int);
void clearShapes(Collision*);
void releaseImage(Heap*,void*);
bool streamLocked();
bool streamReady(int);
void pauseStreaming();
void drainStreaming(int);
void refreshWorld();
void resumeStreaming();
int zoneAt(const ZoneMap*,const Vec*);
void requestBank(int slot,unsigned flags);
unsigned streamBankFlags(int slot);
int bankStreamId(int slot);
void releaseStreamId(int id);
bool intersectTriangle(const Line*,const Byte*,const Face*,Contact*,float*);
bool traceTriangle(const Line*,const Vec*,const Vec*,const Vec*,Vec*,Vec*,float*);
void getCorners(const Face*,const Byte*,Vec*,Vec*,Vec*);
unsigned stringBytes(const char*);
void setCase(char*);
unsigned nameChecksum(const unsigned char*,unsigned,unsigned);

void bindCollisionPool(unsigned flags,Pool*);
bool acceptsBank(int slot,const Vec*);
Rect* collisionBounds(int slot);
void installCollisionBank(int slot,const Directory* rows,void* image);
void releaseCollisionBank(int slot);
void focusCollisionBanks(const Vec*,int=0);
bool inCollisionArea(const Vec*);
bool entityInCollisionArea(const Entity*);
void requestAreaBanks(const Vec*);
void dropUnprotectedBanks();
bool overlapSphereBox(const Sphere*,const Box*);
void normalizeArchivePath(char*);
bool resolveBankSlot(int,int*,int*);
unsigned stringKey(const char*);
void sortNameIndex(NameIndex*);
void initializeBankDefaults();
void initializeCollisionWork();
int countPathEntries(const char*,int);
NameEntry* indexPathEntries(const char*,NameEntry*,int);
OffsetSlot* openArchive(const char*,const char*,bool);
}
} }
#endif
