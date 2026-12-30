#ifndef VCS_CLEAN_ACTIVATION_HPP
#define VCS_CLEAN_ACTIVATION_HPP
#include "../slots/slots.hpp"
namespace clean_slots {
extern "C" {
void startObject(Object*,U);
void activateObjects(World*);
}
}
#endif
