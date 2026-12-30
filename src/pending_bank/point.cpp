#include "../collision/collision_exact.hpp"

namespace clean_camera_collision {
using namespace vcs::clean_collision;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" {
extern Quad pendingPosition;

void setPendingCollision(const Vec* point){
    collisionPending=1;
    Quad in=*reinterpret_cast<const Quad*>(point);
    Quad* dest=&pendingPosition;
    *dest=in;
}
}
}
