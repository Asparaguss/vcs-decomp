#include "../camera_core/view.hpp"
#include "../clump_list/clump.hpp"
namespace clean_scene {
using clean_clump::visitModelObjects;
using vcs::archive::ModelObject;
using clean_actions::Point;
using namespace clean_heap;
struct Point3 {float x,y,z;};
struct Sphere {Point3 center;float radius;};
struct Bounds {Sphere sphere;Point low,high;U tail[8];};
typedef char boundsStride[sizeof(Bounds)==80?1:-1];
extern "C" {
extern Bounds sceneBounds[10];
ModelObject* measureSceneLevel(ModelObject*,int);
}
extern "C" void sizeSceneModel(ModelObject* object,int id)
{
    Bounds& bounds=sceneBounds[id-0x17c];
    // The fourth vector lane is padding and the PSP writes it with the other three.
    Point axis;
    float value=bounds.sphere.radius;
    float previous=value;
    visitModelObjects(object,measureSceneLevel,reinterpret_cast<int>(&value));
    if(previous<20.0f)previous=20.0f;
    if(previous<static_cast<volatile float&>(value))value=previous;
    bounds.sphere.radius=static_cast<volatile float&>(value);
    float minus=-static_cast<volatile float&>(value);axis.v.x=minus;axis.v.y=minus;axis.v.z=minus;
    static_cast<volatile Point*>(&bounds.low)->q=axis.q;
    float plus=static_cast<volatile float&>(value);axis.v.x=plus;axis.v.y=plus;axis.v.z=plus;
    static_cast<volatile Point*>(&bounds.high)->q=axis.q;
}
}
