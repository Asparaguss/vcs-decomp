#include "../clump_list/clump.hpp"
namespace clean_clump {
using clean_atomic::releaseLevel;
extern "C" {
Level* bindLevelTree(Level*,FrameTree*);

Object* bindEachTree(Object* level,int context){
    bindLevelTree(reinterpret_cast<Level*>(level),reinterpret_cast<FrameTree*>(context));
    return 0;
}

Object* releaseLevelCallback(Object* level,int){
    releaseLevel(level);
    // visitModelObjects treats this value as a continuation flag.
    return level;
}
}
}
