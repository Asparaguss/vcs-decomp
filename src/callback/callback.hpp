#ifndef CLEAN_WORLD_CALLBACK_HPP
#define CLEAN_WORLD_CALLBACK_HPP
#include "../world_owner/world_owner.hpp"
namespace clean_world_owner {
// Physical SNC object header while the virtual pointer is established.
struct Record {
    U count;
    const U* methods;
    Callback call;
    Owner* target;
};
typedef char validRecord[sizeof(Record)==sizeof(ListenerRecord) ? 1 : -1];
extern "C" const U vtable_08ba5c48[];
}
#endif
