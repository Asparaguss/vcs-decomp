#ifndef VCS_ARCHIVE_IMAGES_HPP
#define VCS_ARCHIVE_IMAGES_HPP
#include "../pressure/pressure.hpp"
#include "../texture_slots/pool.hpp"
#include "../area/area.hpp"
namespace clean_images {
using clean_pressure::Model;
using clean_pressure::U;
using clean_pressure::Byte;
using clean_pressure::Manager;
using clean_pressure::Entry;
using clean_pressure::Heap;
using clean_pressure::collisionHeap;
using clean_heap::trimImage;
using vcs::clean_collision::installCollisionBank;
using clean_pressure::modelCount;
using clean_slots::Record;
using clean_slots::openArea;
using clean_texture::textureSlots;
using clean_texture::TextureSlot;
using vcs::archive::textureIndex;
using vcs::archive::collisionIndex;
using vcs::archive::entryAt;
using vcs::archive::setMovable;
struct Image {U tag;int id;U bytes,extra,offset,count;};
struct Animation {U pad[5];Byte loaded,tail[23];};
struct AnimationTable {Byte pad[0x10140];Animation* entries;};
struct ModelManager {U pad[2];AnimationTable* table;};
typedef char validTypes[sizeof(Record)==12 && sizeof(Image)==24 && sizeof(TextureSlot)==28 && sizeof(Animation)==44 ? 1 : -1];
extern "C" {
extern ModelManager* modelManager;
void initModelManager();
void retainSlot(int);
void selectSlot(int);
void decrementSlot(int);
void retainAnimation(ModelManager*,int);
void dropAnimation(ModelManager*,int);
int bindModelImage(Manager*,Image*,int);
void decodeDictionary(Image*,int);
void updateAnimations(ModelManager*);
int receiveModel(Manager*,int,Image*,int);
int receiveTexture(Manager*,int,Image*,int);
int receiveCollision(Manager*,int,Image*,int);
int receiveAnimation(Manager*,int,Image*,int);
int decodeTexture(Manager*,Image*,int);
int decodeCollision(Manager*,Image*,int);
int decodeAnimation(Manager*,Image*,int);
}
}
#endif
