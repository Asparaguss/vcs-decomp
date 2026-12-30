#include "../collision/collision_exact.hpp"
#include "../rendering/model.hpp"

namespace clean_camera_collision {
using namespace vcs::clean_collision;
using original::sceneCamera;
extern "C" {
extern unsigned D_08bb4164,D_08bb4168,D_08bb3c10;

void clearPendingCollision(){
    collisionPending=0;
}

void resetCameraCollision(){
    D_08bb4164=0;
    D_08bb4168=0;
    D_08bb3c10=0;
    clearPendingCollision();
}

void streamCameraCollision(){
    const Entity* camera=reinterpret_cast<const Entity*>(&sceneCamera);
    focusCollisionBanks(&camera->position,0);
    drainStreaming(0);
}
}
}
