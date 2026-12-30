#include "../atomic_level/level.hpp"
namespace clean_atomic {
// These wrappers preserve a1 on entry and return the original Level pointer.
extern "C" Level* enableLevelFlags(Level* self,int mask){
    addLevelFlags(self,mask);
    return self;
}
extern "C" Level* disableLevelFlags(Level* self,int mask){
    removeLevelFlags(self,mask);
    return self;
}
}
