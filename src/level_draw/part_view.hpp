#ifndef VCS_CLEAN_PART_VIEW_HPP
#define VCS_CLEAN_PART_VIEW_HPP
#include "../atomic_level/level.hpp"
namespace clean_atomic {
struct Vec {float x,y,z;};
struct Matrix {
    Vec right; U rw;
    Vec forward; U fw;
    Vec up; U uw;
    Vec position; U pw;
};
struct Frame {Byte prefix[0x10];Matrix local,world;};
inline float dot(const Vec& a,const Vec& b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline void difference(Vec& delta,const Vec& a,const Vec& b)
{
    delta.x=a.x-b.x;
    delta.y=a.y-b.y;
    delta.z=a.z-b.z;
}
inline Frame* parent(Level* level){return static_cast<Frame*>(reinterpret_cast<Header*>(level->state[0])->frame);}
typedef char validFrameView[sizeof(Matrix)==64 && sizeof(Frame)==0x90 && sizeof(Vec)==12?1:-1];
}
#endif
