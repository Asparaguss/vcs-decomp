#ifndef VCS_CLUMP_LIST_HPP
#define VCS_CLUMP_LIST_HPP
#include "../frame/frame.hpp"
#include "../atomic_level/level.hpp"

namespace vcs { namespace archive {struct ModelObject;} }
namespace clean_clump {
typedef vcs::archive::ModelObject Object;
typedef Object* (*ModelVisitor)(Object*,int);
using clean_atomic::Level;
struct Clump {
    clean_atomic::Header header;
    FrameLink levels;
    int (*draw)(Object*);
    unsigned alpha;
    void* animations;
};
struct Membership {
    Byte base[0x18];
    Object* owner;
    FrameLink link;
};
typedef char validLayout[sizeof(Clump)==28 && sizeof(Membership)==36 && sizeof(int)==sizeof(void*) ? 1 : -1];
// One PSP-sized context word. Some visitors use an ID and others an address.
extern "C" {
Object* bindEachTree(Object*,int);
Object* releaseLevelCallback(Object*,int);
Object* visitModelObjects(Object*,ModelVisitor,int);
Object* attachClumpLevel(Object*,Level*);
Object* detachClumpLevel(Object*,Level*);
}
}
#endif
