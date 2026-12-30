#include "../scene_heap/scene_heap.hpp"

// Same DirEntry ABI as collision/collision_exact.hpp. Those headers differ
// on an unrelated array initializer and cannot share a translation unit.
namespace vcs { namespace clean_collision {
typedef unsigned char Byte;
struct DirEntry {
    unsigned mode,attributes;
    unsigned long long bytes;
    Byte timestamps[48];
    unsigned location;
    unsigned detail[5];
    char name[256];
    unsigned privateData,dummy;
};
typedef char validEntry[sizeof(DirEntry)==352?1:-1];
extern "C" {
int openDirectory(const char*);
int nextEntry(int,DirEntry*);
void closeDirectory(int);
unsigned stringBytes(const char*);
}
}}

namespace clean_save_requests {
using vcs::clean_collision::DirEntry;
using vcs::clean_collision::openDirectory;
using vcs::clean_collision::nextEntry;
using vcs::clean_collision::closeDirectory;
using vcs::clean_collision::stringBytes;
using clean_heap::fillBytes;
using clean_slots::sceneHeap;
using clean_world_owner::Heap;
using clean_world_owner::activateSceneHeap;
using clean_world_owner::deactivateSceneHeap;
typedef unsigned U;
typedef unsigned char Byte;
// The dispatcher copies a 0x4b0-byte descriptor. Its +4 payload word can
// hold an address or a size-query sentinel. No transfer or dereference here.
struct Request {
    U type;
    U data;
    U dataBytes;
    U extra;
    char* first;
    char* second;
    U* result;
    char slot[20];
    Byte rest[0x480];
};
typedef char validRequest[sizeof(Request)==0x4b0?1:-1];
// PSP timestamps pass by address at two eight-byte-aligned stack offsets.
struct Tick { U low,high; };
typedef char validTick[sizeof(Tick)==8?1:-1];
struct Date {unsigned short year,month,day,hour,minute,second; U microseconds;};
struct Details {
    U mode,attributes;
    unsigned long long bytes;
    Date created,accessed,modified;
    U privateWords[6];
};
typedef char validDetails[sizeof(Date)==16 && sizeof(Details)==88?1:-1];

extern "C" {
void* copyList(void*,const void*,U);
void submitNamed(const char*);
void submitSpaceQuery(char*,char*,U*);
void startSaveRequest(Request*);
extern Byte requestActive,requestDefault,requestSelection,probeDirectories;
extern char newestSlot[20];
int refreshEventThread(int);
void delayThread(U);
extern float waitStep;
void releaseBytes(Byte*);
extern Byte* scratch_08bb14b8;
extern Byte* scratch_08bb14bc;
extern Byte* scratch_08bb14c4;
extern Byte* scratch_08bb14c8;
extern void* service_08bb3468;
void createService_08b68290();
void prepareLists(void*);
void refreshLists(void*);
extern const char saveRoot[17],titlePrefix[10],savePrefix[5],pairFormat[6];
int compareLabelPrefix(const char*,const char*,U);
int formatPath(char*,const char*,...);
int getEntryDetails(const char*,Details*);
int toTicks(const Date*,Tick*);
int compareTicks(const Tick*,const Tick*);
char* copyTextureName(char*,const char*);
}

// The service owns three contiguous rows immediately before radar storage.
extern "C" void saveOverlayRows(const void* service,Byte* dest,U* length){
    Byte* cursor=dest;
    *length=0x960;
    for(int i=0;i<3;++i){
        copyList(cursor,static_cast<const Byte*>(service)+0x1080+i*0x320,0x320);
        cursor+=0x320;
    }
}

extern "C" void submitSave(Request* request){
    request->type=0;
    startSaveRequest(request);
    requestActive=1;
    requestDefault=0;
    requestSelection=0;
}

extern "C" void submitDefault(){
    startSaveRequest(0);
    requestActive=1;
    requestDefault=1;
    requestSelection=0;
}

// Only the four temporary allocations below are released on this path.
// The staging reference at +8 between the two pairs survives the query.
extern "C" void querySaveSpace(char* first,char* second,U* result,U probe){
    Byte active=static_cast<Heap&>(sceneHeap).active;
    probeDirectories=static_cast<Byte>(probe);
    if(active)deactivateSceneHeap(static_cast<Heap*>(&sceneHeap),0);
    *first=0;
    *second=0;
    *result=0;
    submitSpaceQuery(first,second,result);
    while(refreshEventThread(-1)){
        delayThread(10);
        waitStep=0.1f;
    }
    if(scratch_08bb14b8){
        releaseBytes(scratch_08bb14b8);
        scratch_08bb14b8=0;
    }
    if(scratch_08bb14bc){
        releaseBytes(scratch_08bb14bc);
        scratch_08bb14bc=0;
    }
    if(scratch_08bb14c4){
        releaseBytes(scratch_08bb14c4);
        scratch_08bb14c4=0;
    }
    if(scratch_08bb14c8){
        releaseBytes(scratch_08bb14c8);
        scratch_08bb14c8=0;
    }
    if(active)activateSceneHeap(static_cast<Heap*>(&sceneHeap),0);
}

extern "C" int loadNewest(){
    Byte active=static_cast<Heap&>(sceneHeap).active;
    if(active)deactivateSceneHeap(static_cast<Heap*>(&sceneHeap),0);
    submitNamed(newestSlot);
    while(refreshEventThread(-1)){
        delayThread(10);
        waitStep=0.1f;
    }
    if(active)activateSceneHeap(static_cast<Heap*>(&sceneHeap),0);
    return 1;
}

// The native slot format fits in 19 characters plus terminator.
// Compare modification timestamps strictly. The first equal entry wins.
extern "C" int findNewest(){
    U titleSize=stringBytes(titlePrefix);
    U saveSize=stringBytes(savePrefix);
    char path[256];
    Tick current,best;
    DirEntry entry;
    Details details;
    if(!service_08bb3468)createService_08b68290();
    prepareLists(service_08bb3468);
    if(!service_08bb3468)createService_08b68290();
    refreshLists(service_08bb3468);
    fillBytes(newestSlot,0,sizeof(newestSlot));
    fillBytes(&best,0,sizeof(best));
    fillBytes(&entry,0,sizeof(entry));
    int fd=openDirectory(saveRoot);
    if(fd>=0){
        int rc=nextEntry(fd,&entry);
        while(rc>0){
            if(!compareLabelPrefix(titlePrefix,entry.name,titleSize) &&
               !compareLabelPrefix(savePrefix,entry.name+titleSize,saveSize)){
                formatPath(path,pairFormat,saveRoot,entry.name);
                if(getEntryDetails(path,&details)==0){
                    toTicks(&details.modified,&current);
                    if(compareTicks(&current,&best)>0){
                        copyTextureName(newestSlot,entry.name+titleSize);
                        best=current;
                    }
                }
            }
            rc=nextEntry(fd,&entry);
        }
        closeDirectory(fd);
        if(stringBytes(newestSlot))return 1;
        return 0;
    }
    return 0;
}
}
