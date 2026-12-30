#include "pose.hpp"
namespace clean_part_pose {
using clean_vehicle::Matrix;
using clean_vehicle::Quad;
using clean_vehicle::setRotation;
using clean_vehicle::setTranslation;
using clean_vehicle::applyMatrix;

// The stop is committed even when the frame is absent. An attached frame
// is stable across the guard and second read. Valid axes are 0, 1 and 2.
extern "C" void restoreHingeMaximum_08832fa8(Pose* pose) {
    pose->parts[1].motion.angle=pose->parts[1].hinge.maximum;
    if(!pose->upper)return;
    PartFrame* ptr=pose->upper;
    Matrix m;
    m.attach(ptr->rows);
    Vector origin;
    Quad location=static_cast<const volatile Vector*>(&m.rows[3])->q;
    Vector* destination=&origin;
    destination->q=location;
    float angle[3];
    angle[0]=0.0f;angle[1]=0.0f;angle[2]=0.0f;
    float rotation=pose->parts[1].motion.angle;
    angle[pose->parts[1].hinge.axis]=rotation;
    setRotation(&m,angle[0],angle[1],angle[2]);
    setTranslation(&m,origin.v.x,origin.v.y,origin.v.z);
    applyMatrix(&m);
}

extern "C" void restoreHingeMinimum_088330bc(Pose* pose) {
    pose->parts[0].motion.angle=pose->parts[0].hinge.minimum;
    if(!pose->lower)return;
    PartFrame* ptr=pose->lower;
    Matrix m;
    m.attach(ptr->rows);
    Vector origin;
    Quad location=static_cast<const volatile Vector*>(&m.rows[3])->q;
    Vector* destination=&origin;
    destination->q=location;
    float angle[3];
    angle[0]=0.0f;angle[1]=0.0f;angle[2]=0.0f;
    float rotation=pose->parts[0].motion.angle;
    angle[pose->parts[0].hinge.axis]=rotation;
    setRotation(&m,angle[0],angle[1],angle[2]);
    setTranslation(&m,origin.v.x,origin.v.y,origin.v.z);
    applyMatrix(&m);
}
}
