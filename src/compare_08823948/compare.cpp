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
struct Basis {
    Point origin;
    Offset a,b,c;
    B suffix[16];
};
typedef char VerifyBasis[sizeof(Basis)==112 ? 1 : -1];
extern "C" B leaf_08823948(const void*, const Basis* lhs, const Basis* rhs)
{
    int matches = 0;
    if (sameCoordinates(&lhs->origin.pos,&rhs->origin.pos) &&
        lhs->origin.tag==rhs->origin.tag &&
        sameCoordinates(&lhs->a,&rhs->a) &&
        sameCoordinates(&lhs->b,&rhs->b) &&
        sameCoordinates(&lhs->c,&rhs->c))
        matches = 1;
    return matches;
}
}
