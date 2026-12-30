#ifndef VCS_ARCHIVE_NAMED_HPP
#define VCS_ARCHIVE_NAMED_HPP
#include "../images/images.hpp"
#include "../handles/pool.hpp"
namespace clean_named {
using clean_pressure::Model;
using clean_pressure::Manager;
using clean_pressure::Entry;
using clean_pressure::U;
using clean_pressure::Byte;
using clean_pressure::modelCount;
using clean_texture::textureSlots;
using clean_images::retainSlot;
using clean_images::decrementSlot;
using vcs::archive::archiveExtra;
using clean_index::findArchiveEntry;
using vcs::archive::requestImage;
using vcs::archive::releaseArchiveImage;
struct Entity {
    Byte opaque[86];
    short model;
    U other;
    virtual void method1();
    virtual void method2();
    virtual ~Entity();
};
struct Ped : Entity {Byte fields[0xd10-0x60];};
struct Object : Entity {Byte fields[0x220-0x60];};
typedef char validPool[sizeof(Ped)==0xd10 && sizeof(Object)==0x220 ? 1 : -1];
extern "C" {
extern const char* playerNames[17];
extern const char* cutsceneNames[17];
extern const char playerLabel,cutsceneLabel,genericLabel;
U nameKey(const char*);
int keepPed(Ped*);
int mayRemovePed(Ped*);
void removePed(Ped*);
int mayRemoveObject(Object*);
void removeObject(Object*,int);
void unlinkObject(Object*);
void setModelName(Model*,const char*);
Model* modelByKey(U,int*);
void clearModelTexture(Model*);
int findTextureSlot(const char*);
void setModelTexture(Model*,const char*);
void requestNamedImage(Manager*,int,const char*,U);
}
}
#endif
