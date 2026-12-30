#ifndef VCS_ARCHIVE_EVICT_HPP
#define VCS_ARCHIVE_EVICT_HPP
#include "../images/images.hpp"
namespace clean_evict {
using vcs::archive::U;
using vcs::archive::Byte;
using vcs::archive::Link;
using vcs::archive::Entry;
using vcs::archive::Manager;
using vcs::archive::Pending;
using vcs::archive::Heap;
using vcs::archive::requestImage;
using vcs::archive::imageReady;
using vcs::archive::releaseArchiveImage;
using vcs::archive::entryAt;
using vcs::archive::rotateVehicle;
using vcs::archive::textureIndex;
using vcs::archive::animationIndex;
using vcs::archive::setMovable;
using clean_pressure::Model;
using clean_pressure::modelCount;
using clean_pressure::collisionHeap;
using clean_pressure::pendingTexture;
using clean_pressure::pendingAnimation;
using clean_pressure::dictionaryReferences;
using clean_images::ModelManager;
using clean_images::modelManager;
using clean_images::initModelManager;
typedef char validLayout[sizeof(Manager)==0xbc && sizeof(Entry)==20 && sizeof(Pending)==20 ? 1 : -1];
extern "C" {
extern U D_08bb194c;

int animationReferences(ModelManager*,int);
bool dependenciesReady(Manager*,int);
int installImage(Manager*,int,clean_images::Image*);
int readResult(U,int*);
int waitArchiveRead(U);
int evictPending(Manager*,U);
bool evictUnused(Manager*,U);
}
}
#endif
