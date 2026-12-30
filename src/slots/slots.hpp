#ifndef VCS_CLEAN_SLOTS_HPP
#define VCS_CLEAN_SLOTS_HPP
namespace clean_heap {struct Heap;}
namespace clean_slots {
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;

struct Resource { U code; void* data; U other; };
struct ShortBinding { Half key,pad; U source; };
struct List { int count; const ShortBinding* rows; };
struct AltTable { U reserved[8]; List list; };
struct Slot {
    Byte active,pad[3];
    U age;
    int x,y;
    void* image;
    U spare;
    Byte ready,flags[3];
    bool available(){return image!=0;}
    bool valid(){return x>0;}
    void reset(){x=-1;active=0;}
};
struct Image;
struct Group;
struct Primary : Slot {
    union { int count; volatile U groupCount; };
    union { Image* records[32]; const Group* firstGroup[32]; };
};
struct AlternateSlot {
    Byte active,pad[3];
    U age;
    int x,y;
    AltTable* image;
    bool available(){return image!=0;}
    bool valid(){return x>0;}
    void reset(){x=-1;active=0;}
};
struct Rule { Byte first,second,selector,value; Half data; };
struct Subcell { Byte start[12]; Half id; Byte extra[14],variant,rest[19]; };
struct Object;
struct ObjectRow { Object* object; U name,variant,parameter,other,key,tail; };
struct Request;
struct CellRow {Request* first;int offset;};
struct Table {
    Resource* rows;
    CellRow grid[37];
    int count;
    U unknown[96];
    int objects;
    ObjectRow* list;
    U reservedAfterList[2];
    int alternatives;
    Rule* rules;
    int subcells;
    Subcell* subs;
};
struct Descriptor { U kind,info; };
struct Request: Descriptor { U bytes,expanded,padding[2],offset,other; };
struct Job { U kind; void* row; };
struct Owner { U prefix;const U* methods; };
// Guest layout only. initArray and clearHooks own both matrix lifetimes.
struct HookMatrix { U rows[16];void* attachment;U reserved,flags;Byte pad[0x60-0x4c]; };
struct Hook { HookMatrix first;U middle[4];HookMatrix second; };
struct World:Owner {
    U other,textureBytes,regionBytes;
    int area;
    Table* table;
    Byte *region,*scratch;
    Byte* base;
    Primary slots[3];
    AlternateSlot groups[3];
    Slot* primary;
    AlternateSlot* alternate;
    Slot* outgoing;
    AlternateSlot* outgoingAlt;
    Slot* incoming;
    AlternateSlot* incomingAlt;
    Rule* selected;
    U pendingIO;
    bool reload,cancel;
    Byte unused[2];
    U event,semaphore,file,ticket;
    void* staging;
    U kind;
    Request* row;
    U offset;
    int bytes;
    Job jobs[48];
    U queued;
    U options[100];
    void** entries;
    U read,end,next,pending,capacity;
    U reservedAfterRing[3];
    float centreX,centreY;
    U beforeHooks;
    Hook hooks[32];
    U selectedCount;
    Byte extra[0xe10];
    short selectedIndices[8];
    void* vertices;
    // The factory reserves 0x2e00. Observed fields end at 0x2df8.
    Byte tail[8];

    Slot* primaryInput(){return incoming;}
    AlternateSlot* areaInput(){return incomingAlt;}

    // Keep both loads and stores in guest order during the temporary swap.
    void swapPrimary()volatile{
        Slot* active=primary;
        Slot* previous=outgoing;
        primary=previous;
        outgoing=active;
    }
};
typedef char validLayout[
    sizeof(HookMatrix)==0x60 && sizeof(Hook)==0xd0 &&
    sizeof(Table)==0x2d0 && sizeof(World)==0x2e00 && sizeof(Primary)==0xa0 && sizeof(Slot)==28 &&
    sizeof(AlternateSlot)==20 && sizeof(Subcell)==48 && sizeof(Rule)==6 &&
    sizeof(Request)==32 && sizeof(Job)==8 && sizeof(ObjectRow)==28 &&
    sizeof(ShortBinding)==8 && sizeof(Resource)==12 ? 1 : -1];

using clean_heap::Heap;
extern "C" {
extern Heap sceneHeap;
void releaseImage(Heap*,void*);
void ageSlots(World*);
Resource* resource12(World*,U);
Resource* passSecond(World*,Resource*);
void syncImages();
void worldMarker(World*);
void endStaging(World*);
int requestCell(World*,int,int);
int pollBits(U,U,U,U*);
void setBits(U,U);
void clearBits(U,U);
void waitOne(U,int,void*);
void signalOne(U,int);
void cancelRead(U);
int workerThread();
void yieldRead();
void serviceCell(World*,Byte);
void flushWindow(World*);
void retireSlots(World*);

int setOption(World*,U,U);
bool reloadCell(World*);
bool cellIdle(World*);
void drainWindows(World*);
Subcell* lookupSubcell(World*,int,int);
void* resetStaging(World*);
void* resetWorld(World*);
void unloadScene(World*);
void appendPending(World*,void*);
void chooseAlternative(World*,U);
void settleCells(World*,Byte);
void resetQueue(World*);
void lockCell(World*);
void unlockCell(World*);
void signalLoaded(World*);
void signalPending(World*);
void releaseAlternate(World*);
void retirePrimary(World*);
void releaseActive(World*);
void releaseTable(World*,const List*);
void publishTable(World*,const List*,U);
}
}
#endif
