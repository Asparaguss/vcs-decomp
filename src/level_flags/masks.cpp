#include "../atomic_level/level.hpp"
namespace clean_atomic {
extern "C" {
void addLevelFlags(Level* level,int flags){level->flags|=flags;}

void removeLevelFlags(Level* level,int flags){level->flags&=~flags;}
}
}
