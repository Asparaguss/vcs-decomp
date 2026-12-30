namespace clean_slots { struct World; }
namespace clean_save_chunks {
typedef unsigned U;
typedef unsigned char Byte;
extern "C" {
extern clean_slots::World* sceneManager;
void initSceneManager();
void* resetWorld(clean_slots::World*);
void empty_08ab4e74(U);
U readWord_08ab4ec8();
extern U D_08bb146c;
extern Byte* saveWrite;
extern Byte* saveRead;
extern U saveCapacity;
extern Byte* saveTop;
extern Byte* saveEnd;
extern int saveSlots[9];
void* fillBytes(void*,int,U);
void* copyList(void*,const void*,U);
int compareLabelPrefix(const char*,const char*,U);
void clearSaveScratch();
extern Byte* scratch_08bb14b8;
extern Byte* scratch_08bb14bc;
extern Byte* scratch_08bb14c0;
extern Byte* scratch_08bb14c4;
extern Byte* scratch_08bb14c8;
}

// The previous buffer and five scratch references are address words passed to
// a no-op on this revision. Lifetime stays with the world staging allocator.
// Requests advance by a multiple of 64. Capacity is a caller precondition.
extern "C" Byte* reserveSaveArea(U bytes){
    if(!saveTop){
        if(!sceneManager)initSceneManager();
        saveTop=static_cast<Byte*>(resetWorld(sceneManager));
        saveEnd=saveTop+0xbcf70;
    }
    Byte* start=saveTop;
    saveTop+=(bytes+63)&~63u;
    return start;
}

extern "C" void openSaveBuffer(Byte* buffer,U capacity){
    if(D_08bb146c)empty_08ab4e74(D_08bb146c);
    D_08bb146c=reinterpret_cast<U>(buffer);
    saveWrite=buffer;
    saveRead=buffer;
    saveCapacity=capacity;
}

extern "C" U writtenSaveBytes(){
    return reinterpret_cast<U>(saveWrite)-D_08bb146c;
}

// Stock format requires an aligned unsigned length word after each four-byte
// tag. Input payloads are disjoint from the destination and are copied as bytes.
extern "C" void writeSaveChunk(const char* type,const void* source,U bytes){
    if(!source || !bytes)return;
    U padded=(bytes+3)&~3u;
    *saveWrite=type[0];
    ++saveWrite;
    *saveWrite=type[1];
    ++saveWrite;
    *saveWrite=type[2];
    ++saveWrite;
    *saveWrite=type[3];
    ++saveWrite;
    *reinterpret_cast<U*>(saveWrite)=bytes;
    saveWrite+=4;
    fillBytes(saveWrite,0,padded);
    copyList(saveWrite,source,bytes);
    saveWrite+=padded;
}

extern "C" int hasSaveChunk(const char* type){
    if(compareLabelPrefix(reinterpret_cast<const char*>(saveRead),type,4))return 0;
    return 1;
}

extern "C" U saveChunkBytes(){
    return *reinterpret_cast<const U*>(saveRead+4);
}

extern "C" Byte* saveChunkData(){
    return saveRead+8;
}

// The bounded copy advances by the declared length even when truncated.
// Its only direct caller uses the 200-byte SIMP record. The skip operation
// below also consumes the padding of non-word lengths such as STAT.
extern "C" void readSaveChunk(void* target,U capacity){
    U bytes=*reinterpret_cast<const U*>(saveRead+4);
    Byte* source=saveRead+8;
    if(capacity<bytes)copyList(target,source,capacity);
    else copyList(target,source,bytes);
    saveRead+=bytes+8;
}

extern "C" void skipSaveChunk(){
    U bytes=*reinterpret_cast<const U*>(saveRead+4);
    saveRead+=((bytes+3)&~3u)+8;
}

extern "C" void closeSaveBuffer(){
    if(readWord_08ab4ec8()){
        empty_08ab4e74(readWord_08ab4ec8());
        D_08bb146c=0;
        saveWrite=0;
        saveRead=0;
        saveCapacity=0;
    }
    clearSaveScratch();
    saveEnd=0;
    saveTop=0;
}

extern "C" void resetSaveSlots(){
    for(int i=0;i<9;++i)saveSlots[i]=-1;
}

extern "C" void clearSaveScratch(){
    if(scratch_08bb14b8){
        empty_08ab4e74(reinterpret_cast<U>(scratch_08bb14b8));
        scratch_08bb14b8=0;
    }
    if(scratch_08bb14bc){
        empty_08ab4e74(reinterpret_cast<U>(scratch_08bb14bc));
        scratch_08bb14bc=0;
    }
    if(scratch_08bb14c4){
        empty_08ab4e74(reinterpret_cast<U>(scratch_08bb14c4));
        scratch_08bb14c4=0;
    }
    if(scratch_08bb14c0){
        empty_08ab4e74(reinterpret_cast<U>(scratch_08bb14c0));
        scratch_08bb14c0=0;
    }
    if(scratch_08bb14c8){
        empty_08ab4e74(reinterpret_cast<U>(scratch_08bb14c8));
        scratch_08bb14c8=0;
    }
}
}

#include "../player/player.hpp"
#include "../label_service/bank.hpp"
#include "../transition/transition.hpp"
namespace clean_save_chunks {
typedef unsigned U;
typedef unsigned char Byte;
using clean_player::PlayerInfo;
using clean_player::playerTable;
using clean_labels::Language;
using clean_transition::Control;
extern "C" {
extern U restoreWord;
extern Language labelLanguage;
extern U labelLanguageReady;
extern Byte currentPlayerIndex;
extern void* service_08bb343c;
extern Byte* service_08bb3454;
extern Control service_08bb3bb8;
extern const char tag_SIMP[5],tag_SRPT[5],tag_GRGE[5],tag_PLYR[5],tag_STAT[5],tag_OVER[5];
Language* initLabelLanguage(Language*);
void prepareSaveRestore();
int readScriptBytes(const Byte*,U);
void restoreSimpleState(const Byte*);
void loadGarageFields(const Byte*,U);
void afterGarage_088807a8();
void afterGarage_0882c3c8();
void loadPlayerFields(PlayerInfo*,const Byte*,U);
void loadStats(const Byte*,U);
void createRadarService();
void restoreOverlayRows(void*,const Byte*,U);
void detachArchive();
void createService_08b65e44();
U readWord_089c70a8(const U*);
U readWord_089c70b8(const U*);
void applySetting8(Control*,Byte);
void applySetting7(Control*,Byte);
}

static inline const U* settings(){
    if(!service_08bb3454)createService_08b65e44();
    return reinterpret_cast<const U*>(service_08bb3454);
}

static inline void* radar(){
    if(!service_08bb343c)createRadarService();
    return service_08bb343c;
}

static inline void ensureLanguage(){
    U ready=labelLanguageReady;
    if(!ready){
        ready=1;
        labelLanguageReady=ready;
        initLabelLanguage(&labelLanguage);
    }
}

// The caller supplies complete, internally valid records in the stock format.
// A missing tag or script mismatch still closes the buffer without rollback.
extern "C" int restoreSaveChunks(){
    U simple[50];
    restoreWord=0;
    ensureLanguage();
    prepareSaveRestore();

    if(!hasSaveChunk(tag_SIMP)){closeSaveBuffer();return 0;}
    readSaveChunk(simple,sizeof(simple));
    if(!hasSaveChunk(tag_SRPT)){closeSaveBuffer();return 0;}
    if(!readScriptBytes(saveChunkData(),saveChunkBytes())){closeSaveBuffer();return 0;}
    skipSaveChunk();
    restoreSimpleState(reinterpret_cast<const Byte*>(simple));

    if(!hasSaveChunk(tag_GRGE)){closeSaveBuffer();return 0;}
    loadGarageFields(saveChunkData(),saveChunkBytes());
    skipSaveChunk();
    afterGarage_088807a8();
    afterGarage_0882c3c8();

    if(!hasSaveChunk(tag_PLYR)){closeSaveBuffer();return 0;}
    loadPlayerFields(&playerTable[currentPlayerIndex],saveChunkData(),saveChunkBytes());
    skipSaveChunk();
    if(!hasSaveChunk(tag_STAT)){closeSaveBuffer();return 0;}
    loadStats(saveChunkData(),saveChunkBytes());
    skipSaveChunk();
    if(!hasSaveChunk(tag_OVER)){closeSaveBuffer();return 0;}
    restoreOverlayRows(radar(),saveChunkData(),saveChunkBytes());
    skipSaveChunk();

    detachArchive();
    applySetting8(&service_08bb3bb8,static_cast<Byte>(readWord_089c70a8(settings())));
    applySetting7(&service_08bb3bb8,static_cast<Byte>(readWord_089c70b8(settings())));
    closeSaveBuffer();
    return 1;
}
}
