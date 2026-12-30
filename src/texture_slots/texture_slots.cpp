#include "pool.hpp"
namespace clean_heap {struct Heap;}
namespace clean_slots { typedef unsigned U; struct Record { U kind,info; void* value; }; }
namespace vcs { namespace clean_collision {
using clean_heap::Heap;
extern "C" {
    extern Heap collisionHeap;
    void retainField(void*,int,int);
    void forgetField(void*,int);
    void releaseImage(Heap*,void*);
}
}}
namespace clean_texture {
using namespace vcs::clean_collision;
extern "C" {
    extern void* textureSlotImage;
    extern const char radarPrefix[8]; // "radar"
    int comparePrefix(const char*,const char*,unsigned);
    void* releaseTexture(void*,void*);
    void* visitTextures(void*,void*(*)(void*,void*),void*);
    void setMovable(Heap*,void*,bool);
    void removeTexture(int);
    void releasePoolEntry_08b70918(Slots*,TextureSlot*);
    void deleteSlots(Slots*,int);
    void discardUnusedSlots();
    void destroySlotPool();
    void discardSlot(int);
    void detachDictionary(int);
    int slotRefs(int);
    TextureSlot* allocateSlot(Slots*);
    char* copyTextureName(char*,const char*);
    int slotIndex(Slots*,TextureSlot*);
    void* selectDictionary(void*);
    unsigned readWord_08a65984();
    void* openArea(clean_slots::Record*,void*,unsigned);
    unsigned openReadChannel(const char*);
    unsigned readChannelSize(unsigned);
    void reserveStreaming(unsigned);
    void* allocateImage(Heap*,unsigned);
    int readChannel(unsigned,void*,unsigned);
    void closeChannel(unsigned);
}
inline Byte slotExists(int i) { return textureSlots->get(i)!=0; }

// 08aaeafc
extern "C" void destroySlotPool() {
    deleteSlots(textureSlots,3);
    textureSlots=0;
}

// 08aaeb20
extern "C" void discardUnusedSlots() {
    for(int i=0;i<840;++i)
        if(slotExists(i) && !slotRefs(i))discardSlot(i);
}

// 08aaebc8
// Caller supplies a name that fits the twenty-byte field including its NUL.
extern "C" int addTextureSlot(const char* name) {
    TextureSlot* s=allocateSlot(textureSlots);
    s->dictionary=0;
    s->refs=0;
    s->pins=0;
    copyTextureName(s->name,name);
    return slotIndex(textureSlots,s);
}

// 08aaec20
extern "C" void discardSlot(int i) {
    detachDictionary(i);
    releasePoolEntry_08b70918(textureSlots,textureSlots->get(i));
}

// 08aaee00
// Radar dictionaries keep both counts. All other names reset them.
extern "C" int attachDictionary(int i,void* dictionary,void*) {
    TextureSlot* s=textureSlots->get(i);
    s->dictionary=dictionary;
    if(comparePrefix(s->name,radarPrefix,5)) {
        s->refs=0;
        s->pins=0;
    }
    retainField(&s->dictionary,3,1);
    return s->dictionary!=0;
}

// 08aaeea8
extern "C" void detachDictionary(int i) {
    TextureSlot* s=textureSlots->get(i);
    if(s->dictionary) {
        visitTextures(s->dictionary,releaseTexture,0);
        forgetField(&s->dictionary,3);
        releaseImage(&collisionHeap,static_cast<Byte*>(s->dictionary)-32);
    }
    s->dictionary=0;
    s->refs=0;
    s->pins=0;
}

// 08aaef5c
extern "C" void selectSlot(int i) {
    TextureSlot* s=textureSlots->get(i);
    selectDictionary(s->dictionary);
}

// 08aaefc8
extern "C" void saveDictionary() {
    textureSlotImage=reinterpret_cast<void*>(readWord_08a65984());
}

// 08aaefe8
extern "C" void restoreDictionary() {
    selectDictionary(textureSlotImage);
    textureSlotImage=0;
}

// 08aaf008
extern "C" void retainSlot(int i) {
    TextureSlot* s=textureSlots->get(i);
    ++s->refs;
}

// 08aaf068
// Movement is disabled on the first pin and reenabled on the last unpin.
extern "C" void pinSlot(int i) {
    TextureSlot* s=textureSlots->get(i);
    ++s->refs;
    if(!s->pins && s->dictionary)
        setMovable(&collisionHeap,static_cast<Byte*>(s->dictionary)-32,0);
    ++s->pins;
}

// 08aaf118
extern "C" void releaseSlot(int i) {
    TextureSlot* s=textureSlots->get(i);
    --s->refs;
    if(s->refs<=0)removeTexture(i);
}

// 08aaf19c
extern "C" void unpinSlot(int i) {
    TextureSlot* s=textureSlots->get(i);
    --s->refs;
    if(!--s->pins && s->dictionary)
        setMovable(&collisionHeap,static_cast<Byte*>(s->dictionary)-32,1);
}

// 08aaf24c
extern "C" void decrementSlot(int i) {
    TextureSlot* s=textureSlots->get(i);
    --s->refs;
}

// 08aaf2ac
extern "C" int slotRefs(int i) {
    TextureSlot* s=textureSlots->get(i);
    return s->refs;
}

// 08aaf304
// The new table is already populated. Restore references only on active slots.
extern "C" void installTextureSlots(void* image,Slots* slots) {
    if(textureSlots) {
        discardUnusedSlots();
        destroySlotPool();
    }
    textureSlots=slots;
    textureSlotImage=image;
    for(int i=0;i<840;++i) {
        if(slotExists(i))
            textureSlots->get(i)->refs=textureSlots->get(i)->dictionary!=0;
    }
}

// 08aaf460
extern "C" void decodeDictionary(void* image,int slot) {
    clean_slots::Record request;
    Byte mode=0;
    request.kind=('t'<<16)|('e'<<8)|'x';
    request.info=0;
    request.value=openArea(&request,image,mode);
    attachDictionary(slot,request.value,image);
    setMovable(&collisionHeap,image,1);
}

// 08aaf4d4
extern "C" void readDictionary(const char* path,int slot) {
    unsigned handle=openReadChannel(path);
    if(!handle)return;
    unsigned size=readChannelSize(handle);
    reserveStreaming(size);
    void* image=allocateImage(&collisionHeap,size);
    readChannel(handle,image,size);
    closeChannel(handle);
    decodeDictionary(image,slot);
}
}
