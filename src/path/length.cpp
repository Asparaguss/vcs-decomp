#include "../collision/collision_exact.hpp"
namespace vcs { namespace clean_collision {
extern "C" unsigned stringBytes(const char* p){
    const char* start=p;
    while(*p)++p;
    return p-start;
}
} }
