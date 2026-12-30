#ifndef CLEAN_WORLD_RELEASE_HPP
#define CLEAN_WORLD_RELEASE_HPP
#include "../slots/slots.hpp"
namespace clean_release {
typedef unsigned U;
typedef unsigned char Byte;
using clean_slots::World;
using clean_slots::Hook;
using clean_slots::HookMatrix;
extern "C" {
extern const U vtable_08ba955c[],vtable_08ba956c[],vtable_08ba8f9c[];
extern World* sceneManager;
void clearHooks(void*,U,U,void (*)(void*,U),U,U);
void releaseMatrix(void*);
void freeObject(Byte*);
}
}
#endif
