#ifndef VCS_CHANNEL_HISTORY_HPP
#define VCS_CHANNEL_HISTORY_HPP
#include "../packet_fields/record.hpp"
namespace clean_channels {
struct Member {Byte id;Byte rest[55];};
struct Group {
    Byte prefix[12];
    Member *first,*last,*limit;
    History **historyBegin,**historyEnd,**historyLimit;
};
struct Stamp { short number; };
struct History {
    Byte prefix[4];
    Byte found;
    Byte opaque[5];
    Stamp stamp;
    Byte contents[0x60-0xc];
    Record* current;
    Group* group;
    Byte opaque2[4];
    const unsigned* methods;
};
typedef char historySize[sizeof(History)==0x70 && sizeof(Member)==56 && sizeof(Group)==0x24?1:-1];
extern "C" History* initHistory(History*);
}
#endif
