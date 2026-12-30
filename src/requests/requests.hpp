#ifndef VCS_ARCHIVE_REQUEST_HPP
#define VCS_ARCHIVE_REQUEST_HPP
#include "../images/images.hpp"
#include "../vehicles/vehicles.hpp"
#include "../readers/async_io.hpp"
#include "../dependencies/dependencies.hpp"
namespace clean_request {
using vcs::archive::U;
using vcs::archive::Byte;
using vcs::archive::Heap;
using vcs::archive::Link;
using vcs::archive::Entry;
using vcs::archive::Pending;
using vcs::archive::Manager;
using vcs::archive::makePending;

using vcs::archive::countLinks;
using vcs::archive::setMovable;
using vcs::archive::cancelRead;
using vcs::archive::entryAt;
using vcs::archive::textureIndex;
using vcs::archive::collisionIndex;
using vcs::archive::animationIndex;
using vcs::archive::reserveImageSpace;
using vcs::clean_collision::releaseCollisionBank;
using vcs::clean_collision::collisionHeap;
using vcs::clean_collision::modelCount;
using clean_pressure::Model;
using clean_pressure::sceneManager;
using clean_pressure::initSceneManager;
using clean_pressure::pendingAnimation;
using clean_slots::World;
using clean_slots::Record;
using clean_slots::openArea;
using clean_slots::lookupSubcell;
using clean_images::Image;
using clean_images::ModelManager;
using clean_images::modelManager;
using clean_images::initModelManager;
using clean_heap::trimImage;
using clean_heap::reserveObject;
using clean_deps::requestDependencies;
using clean_deps::archiveLog;
using clean_read::requestRead;
using clean_read::seekImage;
using clean_read::tagRead;
typedef clean_admission::Model Vehicle;
typedef char validLayout[sizeof(Manager)==0xbc && sizeof(Entry)==20 &&
    sizeof(Pending)==20 && sizeof(Model)==40 && sizeof(Vehicle)==632 ? 1 : -1];
extern "C" {
extern const char modelLabel,textureLabel,collisionLabel,animationLabel;
extern const char releaseFormat[];
void installAnimations(ModelManager*,int,void*,Image*);
int readDeferred();
void releaseVehicleVariant(int,int);
void detachDictionary(int);
void releaseAnimations(ModelManager*,int);
int evictPending(Manager*,U);
}
}
#endif
