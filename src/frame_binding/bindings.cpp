#include "../frame/frame.hpp"
#include "../atomic_level/level.hpp"
namespace clean_frame {
using clean_atomic::Level;
struct FrameAnimation;
struct TreeAnimation { unsigned flags; int count; FrameAnimation* animation; };
struct Rotation { float x,y,z,w; };
extern "C" {
void quaternionMatrix(const Rotation*,FrameMatrix*);

void rotationMatrix(const Rotation* rotation,FrameMatrix* out){
    float x=rotation->x,y=rotation->y,z=rotation->z,w=rotation->w;
    Rotation v={x,y,z,w};
    quaternionMatrix(&v,out);
}

int bindFrameAnimation(FrameTree* tree,FrameAnimation* animation){
    reinterpret_cast<TreeAnimation*>(tree)->animation=animation;
    return 1;
}

Level* bindLevelTree(Level* level,FrameTree* tree){
    level->extra=reinterpret_cast<unsigned>(tree);
    return level;
}
}
}
