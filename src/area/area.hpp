#ifndef VCS_CLEAN_AREA_HPP
#define VCS_CLEAN_AREA_HPP
#include "../slots/slots.hpp"
namespace clean_slots {
struct Record { U kind,info; void* value; };
typedef char validLayout[sizeof(Record)==12 ? 1 : -1];
extern "C" {
void* openArea(Record*,void*,U);
void readArea(World*,void*);
}
}
#endif
