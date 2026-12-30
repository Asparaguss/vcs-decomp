#ifndef CLEAN_READ_EVENTS_HPP
#define CLEAN_READ_EVENTS_HPP
#include "../slots/slots.hpp"
namespace clean_slots {
extern "C" {
extern Byte ioWaitFlag;
int serviceEvents();
void advanceDevice();
void delayThread(U);
}
}
#endif
