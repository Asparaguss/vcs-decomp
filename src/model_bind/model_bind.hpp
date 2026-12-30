#ifndef VCS_ARCHIVE_BINDING_HPP
#define VCS_ARCHIVE_BINDING_HPP
#include "../images/images.hpp"
namespace clean_binding {
using vcs::archive::U;
using vcs::archive::Byte;
using vcs::archive::Heap;
using vcs::archive::Entry;
using vcs::archive::Manager;
using vcs::archive::setMovable;
using vcs::archive::entryAt;
using vcs::archive::markModelObject;
using vcs::clean_collision::collisionHeap;
using vcs::clean_collision::modelCount;
using clean_pressure::Model;
using clean_slots::Record;
using clean_slots::openArea;
using clean_images::Image;
using clean_images::ModelManager;
using clean_images::modelManager;
using clean_images::initModelManager;
using clean_images::retainAnimation;
using clean_heap::trimImage;
typedef vcs::archive::ModelObject Object;
extern "C" {
Object* visitModelObjects(Object*,Object*(*)(Object*,int),int);
int modelDictionaryReferences(Model*);
void retainModelTexture(Model*);
}
}
#endif
