#include "../hinges/matrix.hpp"
namespace clean_scene {
typedef unsigned char Byte;
struct Fade {Byte alpha,mode,ticks;};
}

namespace clean_pose {
using clean_scene::Byte;
using clean_scene::Fade;
using clean_vehicle::Matrix;
using clean_vehicle::Vector;
using clean_vehicle::setTranslation;
extern "C" {
    void setScale(Matrix*,float);
    void identityMatrix(Matrix*,float angle);
}

extern "C" Matrix* initMatrix(Matrix* m) {
    m->attachment=0;
    m->owns=0;
    setScale(m,1.f);
    return m;
}

// Replace the rotation with one about Z by angle, keeping the translation.
extern "C" void clearRotation(Matrix* m,float angle) {
    Vector p;
    const volatile Vector* from=&m->rows[3];
    p.q=from->q;
    identityMatrix(m,angle);
    setTranslation(m,p.v.x,p.v.y,p.v.z);
}

extern "C" Fade* initFade(Fade* state) {
    Byte mode=1;
    state->alpha=0;
    state->mode=mode;
    state->ticks=0;
    return state;
}
}
