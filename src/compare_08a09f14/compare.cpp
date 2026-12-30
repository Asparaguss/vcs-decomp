typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
#include "../scene/scene_layout.hpp"
namespace clean_scene { extern "C" bool sameCoordinates(const Offset*,const Offset*); }
using clean_scene::Offset;
using clean_scene::sameCoordinates;
namespace clean_tagged {
struct Point {
    B prefix[16];
    Offset pos;
    B tag;
    B tail[15];
};
typedef char VerifyPoint[sizeof(Point)==48 ? 1 : -1];
extern "C" B leaf_08a09f14(const Point* lhs, const Point* rhs)
{
    int matches = 0;
    if (sameCoordinates(&lhs->pos,&rhs->pos) &&
        lhs->tag==rhs->tag)
        matches = 1;
    return matches;
}
}
