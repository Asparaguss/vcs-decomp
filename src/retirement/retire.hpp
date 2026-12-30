#ifndef VCS_CLEAN_RETIRE_SLOTS_HPP
#define VCS_CLEAN_RETIRE_SLOTS_HPP
#include "../slots/slots.hpp"
namespace clean_slots {
struct Binding { volatile U token; U source; };
struct Group { const Binding* rows; unsigned short count,pad; };
// The outgoing slot carries a directory after its 28-byte common header.
// Only its table pointer, count, and indexed walk are observed here.
typedef Primary OutgoingSlot;
typedef char validRetireLayout[sizeof(OutgoingSlot)==0xa0 &&
    sizeof(Binding)==8 && sizeof(Group)==8 ? 1 : -1];
}
#endif
