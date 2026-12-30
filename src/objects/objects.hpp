#ifndef VCS_CLEAN_OBJECT_CHOICES_HPP
#define VCS_CLEAN_OBJECT_CHOICES_HPP
#include "../window/window.hpp"
namespace clean_slots {
extern "C" {
int objectToHandle(ObjectPool*,Object*);
void startObject(Object*,U);
int findObject(World*,U);
void chooseObjects(World*,U,U);
}
}
#endif
