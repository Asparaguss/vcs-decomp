#ifndef CLEAN_LEVEL_HPP
#define CLEAN_LEVEL_HPP
#include "../table/types.hpp"
namespace clean_atomic {
using namespace clean_heap;
using namespace clean_table;
typedef int Quad __attribute__((mode(V4SF)));
struct PaletteRow {Quad rows[4];};
struct Skin {
    U count;
    U reserved[2];
    PaletteRow* matrices;
    Byte extra[36];
};
struct Header {
    Byte type,subtype,flags,changes;
    void* frame;

    void start(Byte kind){
        type=kind;
        changes=0;
        flags=0;
        frame=0;
    }
};
struct Packet { U bytes,fields[3]; };
struct Geometry {
    Header header;
    short references,options;
    Table materials;
    Skin* skin;
    U reserved;
    Packet packet;
};
struct Level {
    Header header;
    struct Link {void *next,*previous;} link;
    U sync;
    Geometry* geometry;
    U state[3];
    Level* (*draw)(Level*);
    short model,flags;
    U extra,tail;
};
typedef char levelSize[sizeof(Level)==52 && sizeof(Skin)==52 && sizeof(Geometry)==48 && sizeof(PaletteRow)==64 ? 1 : -1];
extern "C" {
void* reserveArray(U);
void freeObject(Byte*);
Table* startTable(Table*);
Entry* createEntry();
int appendRetained(Table*,Entry*);
void* copyList(void*,const void*,U);
void* initialize_0895b9c8(void*,void*);
void detachLevelFrame(void*);
void* retainInstance(void*,int);
void* dropInstance(void*,int);
U readWord_08968f88(const U*);
Geometry* setLevelSkin(Geometry*,Skin*);
void setLevelModel(Level*,void*);
Level* drawDefaultLevel(Level*);
Geometry* addLevelGeometryRef(Geometry*);
int destroyGeometry(Geometry*);
Level* createLevel();
Level* setLevelGeometry(Level*,Geometry*,int);
Geometry* createLevelGeometry(const Packet*);
Entry* copyLevelAttachment(Entry*,const Entry*,int,int);
int startPalette(Skin*,U,const PaletteRow*);
Skin* createPalette(U,const PaletteRow*);
void* cloneLevel(Level*,int);
int releaseLevel(void*);
void addLevelFlags(Level*,int);
void removeLevelFlags(Level*,int);
Level* enableLevelFlags(Level*,int);
Level* disableLevelFlags(Level*,int);
Byte* levelData(Level*);
}
}
#endif
