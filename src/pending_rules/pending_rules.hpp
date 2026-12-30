#ifndef CLEAN_QUEUE_GROUPS_HPP
#define CLEAN_QUEUE_GROUPS_HPP
#include "../slots/slots.hpp"
namespace clean_slots {
// Group admission uses a four-byte predicate. The six-byte world alternatives
// have their own record type and field order.
struct GroupRule {Byte selector,expected;Half index;};
struct Image {Byte prefix[44];Half count,pad;GroupRule* rules;};
}
namespace clean_queue {
using clean_slots::U;
using clean_slots::Byte;
using clean_slots::World;
using clean_slots::Primary;
using clean_slots::Image;
using clean_slots::worldMarker;
typedef clean_slots::GroupRule Rule;
typedef clean_slots::Table Directory;
typedef char validLayout[sizeof(Rule)==4 && sizeof(Image)==52 ? 1 : -1];
extern "C" int testRule(U,U);
}
#endif
