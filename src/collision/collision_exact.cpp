#include "collision_exact.hpp"
namespace vcs { namespace clean_collision {

static inline Bank* getBank(int slot) {
    if(slot<0 || slot>=collisionPool->count)return 0;
    if(collisionPool->status[slot]&128)return 0;
    return &collisionPool->records[slot];
}
static inline bool occupied(int slot) {
    return getBank(slot)!=0;
}
static inline int banksTotal(const Pool* p) { return p->count; }

// 088091f4. Eligibility uses the area number. The separate wait test uses the point.
extern "C" bool acceptsBank(int slot,const Vec*) {
    if(occupied(slot)) {
        if(slot<24)return true;
        return slot==collisionArea+23;
    }
    return false;
}

static inline Model* modelFor(int id) {
    return id<modelCount ? models[id] : 0;
}
static inline bool carriesCollision(int id) {
    return modelFor(id)->collision!=0;
}
static inline void setCollision(Model* model,Collision* pointer,bool owner) {
    model->collision=pointer;
    model->active=owner;
}
static inline void registerCollision(Model* model,Collision* pointer,bool owner) {
    model->active=owner;
    model->collision=pointer;
}

// 08809288. Called only for an allocated slot and valid model directory.
extern "C" void installCollisionBank(int slot,const Directory* rows,void* image) {
    Bank* bank=getBank(slot);
    bank->image=image;
    retainField(&bank->image,1,1);
    for(const Directory* p=rows;p->id!=-1;++p) {
        Model* model=modelFor(p->id);
        p->collision->slot=Byte(slot & 255);
        registerCollision(model,p->collision,true);
        retainField(&model->collision,1,1);
    }
    bank->active=true;
}

// 088093ac. Clear every shape before unpublishing even the first model.
extern "C" void releaseCollisionBank(int slot) {
    Bank* bank=getBank(slot);
    bank->active=false;
    for(int i=0;i<9000;++i) {
        if(modelFor(i) && carriesCollision(i)) {
            Collision* c=models[i]->collision;
            if(c->slot==slot)clearShapes(c);
        }
    }
    for(int i=0;i<9000;++i) {
        if(modelFor(i) && carriesCollision(i) && models[i]->collision->slot==slot) {
            Model* model=modelFor(i);
            setCollision(model,&defaultCollision,false);
            forgetField(&model->collision,1);
        }
    }
    if(bank->image) {
        forgetField(&bank->image,1);
        releaseImage(&collisionHeap,bank->image);
        bank->image=0;
    }
}

// 088095a8. The original adds the field displacement even on a failed lookup.
extern "C" Rect* collisionBounds(int slot) {
    Bank* bank=getBank(slot);
    return reinterpret_cast<Rect*>(reinterpret_cast<unsigned>(bank)+8);
}

struct FloorPoint { float x,y; FloorPoint(const Vec* v):x(v->x),y(v->y){} };
static inline bool containsPoint(const Rect* rect,const FloorPoint& p) {
    if(p.x<rect->left || p.x>rect->right || p.y<rect->bottom || p.y>rect->top)return false;
    return true;
}

// 08809600. Release distant banks before enqueuing the current set.
extern "C" void focusCollisionBanks(const Vec* point,int) {
    bool wait=false;
    if(streamLocked() && !escapeStreamLock)return;
    for(int i=1;i<banksTotal(collisionPool);++i) {
        if(occupied(i)) {
            bool active=acceptsBank(i,point);
            if(!active)releaseStreamId(bankStreamId(i));
        }
    }
    for(int i=1;i<banksTotal(collisionPool);++i) {
        if(occupied(i)) {
            bool active=acceptsBank(i,point);
            if(active) {
                if(!streamReady(bankStreamId(i))) {
                    if(containsPoint(collisionBounds(i),FloorPoint(point)))wait=true;
                }
                requestBank(i,0x21);
            }
        }
    }
    collisionPending=0;
    if(wait) {
        pauseStreaming();
        drainStreaming(1);
        refreshWorld();
        resumeStreaming();
    }
}

// 0880988c. Slot zero is reserved.
extern "C" void requestAreaBanks(const Vec* point) {
    for(int i=1;i<banksTotal(collisionPool);++i)
        if(occupied(i) && acceptsBank(i,point))requestBank(i,9);
}

// 08809958 and 08809984. The entity position begins at offset 48.
extern "C" bool inCollisionArea(const Vec* point) {
    return zoneAt(collisionZones,point)==collisionArea;
}

extern "C" bool entityInCollisionArea(const Entity* entity) {
    return inCollisionArea(&entity->position);
}

// 088099b0. Renew the pool after the release service.
extern "C" void dropUnprotectedBanks() {
    for(int i=1;i<banksTotal(collisionPool);++i)
        if(occupied(i) && !(streamBankFlags(i)&0x82))
            releaseStreamId(bankStreamId(i));
}

// 08809a78. The published flags are a single byte.
extern "C" void bindCollisionPool(unsigned flags,Pool* pool) {
    collisionPool=pool;
    collisionFlags=Byte(flags);
}

// 08809a84. A cleanup record follows construction of the resident fallback.
extern "C" void initializeBankDefaults() {
    initDefault(&defaultCollision);
    registerCleanup(&bankCleanup);
}

// 08809abc. The input archive name must include a non-space character.
extern "C" void normalizeArchivePath(char* path) {
    setCase(path);
    char* end=path+stringBytes(path)-1;
    while(*end==' ')*end--=0;
    for(char* p=path;*p;++p)
        if(*p=='\\')*p='/';
}

// 08809b44. The native table chooses the last vacant entry. It does not
// close an already opened descriptor on table exhaustion.
extern "C" OffsetSlot* openArchive(const char* source,const char* mode,bool allowStream) {
    char name[256];
    copyPath(name,source,256);
    normalizeArchivePath(name);
    bool stream=false;
    int flags=0;
    if(findChar(mode,'s'))stream=true;
    if(findChar(mode,'r') || findChar(mode,'+'))flags=1;
    if(findChar(mode,'w'))flags|=0x602;
    int fd;
    if(stream && allowStream) {
        int result=openStreamingFile(name,flags,0777);
        fd=result;
    } else {
        int result=openPlainFile(name,flags,0777);
        fd=result;
    }
    if(fd<0)return 0;
    if(!slotsReady) {
        slotsReady=1;
        initArray(archiveSlots,16,sizeof(OffsetSlot),initOffsetSlot);
    }
    OffsetSlot* free=0;
    for(unsigned i=0;i<16;++i)
        if(archiveSlots[i].fd<0)free=&archiveSlots[i];
    if(!free)return free;
    free->fd=fd;
    free->streaming=stream;
    if(!stream) {
        const long long start=archiveStart;
        free->length=unsigned(seekArchive(free->fd,start,2));
        seekArchive(free->fd,start,0);
    }
    return free;
}

// 08809d4c. Sound channel masks use the 24+4 bit banks at 08bb4780.
extern "C" bool resolveBankSlot(int id,int* slot,int* group) {
    if(id<28) {
        if(id>=24) {
            *slot=id-24;
            *group=1;
        } else {
            *slot=id;
            *group=0;
        }
        return true;
    }
    return false;
}

// 088b0818. The two work arrays are initialized before linking cleanup.
extern "C" void initializeCollisionWork() {
    initArray(rayLines,4,sizeof(rayLines[0]),initLine);
    initArray(rayBoxes,32,sizeof(rayBoxes[0]),initBox);
    registerCleanup(&workCleanup);
}

// 088b11e0. Tangency passes. All coordinates and radii are finite.
extern "C" bool overlapSphereBox(const Sphere* s,const Box* box) {
    // Keep the original axis order and read each box endpoint only when needed.
    const float x=s->x,r=s->radius;
    const volatile Box* bounds=box;
    if(s->x+r<bounds->low.x || x-r>bounds->high.x)return false;
    const float y=s->y;
    if(s->y+r<bounds->low.y || y-r>bounds->high.y)return false;
    const float z=s->z;
    if(s->z+r<bounds->low.z || z-r>bounds->high.z)return false;
    return true;
}

// 088b4fa8. The directory key uses the native byte count and initial value.
extern "C" unsigned stringKey(const char* name) {
    return nameChecksum(reinterpret_cast<const unsigned char*>(name),stringBytes(name),0x04c11db7u);
}

// 088b4fe0 and 088b50e4. Both passes require bounded paths with trailing
// separator on the original prefix. Any nonpositive read ends a pass.
extern "C" int countPathEntries(const char* prefix,int recursive) {
    int count=0;
    char name[256];
    DirEntry entry;
    int fd=openDirectory(prefix);
    if(fd<0)return 0;
    for(;;) {
        if(nextEntry(fd,&entry)<=0)break;
        if((entry.mode&0xf000)==0x1000) {
            if(recursive) {
                formatPath(name,subdirFormat,prefix,entry.name);
                count+=countPathEntries(name,recursive);
            }
        } else ++count;
    }
    closeDirectory(fd);
    return count;
}

extern "C" NameEntry* indexPathEntries(const char* prefix,NameEntry* out,int recursive) {
    char name[256];
    DirEntry entry;
    int fd=openDirectory(prefix);
    if(fd<0)return out;
    for(;;) {
        if(nextEntry(fd,&entry)<=0)break;
        if((entry.mode&0xf000)==0x1000) {
            if(recursive) {
                formatPath(name,subdirFormat,prefix,entry.name);
                out=indexPathEntries(name,out,recursive);
            }
        } else {
            formatPath(name,pathFormat,prefix,entry.name);
            out->key=pathKey(name);
            out->offset=entry.location;
            out->length=unsigned(entry.bytes);
            ++out;
        }
    }
    closeDirectory(fd);
    return out;
}

// 088b5234. The outer item exchanges with each smaller unsigned key.
extern "C" void sortNameIndex(NameIndex* table) {
    for(int i=0;i<table->count-1;++i) {
        for(int j=i+1;j<table->count;++j) {
            if(table->items[j].key<table->items[i].key) {
                unsigned offset=table->items[j].offset;
                unsigned key=table->items[j].key;
                unsigned length=table->items[j].length;
                table->items[j].offset=table->items[i].offset;
                table->items[j].key=table->items[i].key;
                table->items[j].length=table->items[i].length;
                table->items[i].offset=offset;
                table->items[i].key=key;
                table->items[i].length=length;
            }
        }
    }
}
} }
