#include "collision_exact.hpp"
namespace vcs { namespace clean_collision {

// Both views begin with the same three float members. Only xyz transfers
// to the result, preserving the existing contact depth beside the point.
union ContactVector { Vec vec; Coordinates xyz; };
static inline void setPart(Byte& b,Byte value) { b=value; }

// 088b18ec. An equal depth leaves the previous hit untouched.
extern "C" bool intersectTriangle(const Line* line,const Byte* vertices,const Face* face,
                                  Contact* hit,float* fraction) {
    Vec a,b,c;
    ContactVector point,normal;
    float time;
    getCorners(face,vertices,&a,&b,&c);
    ContactVector* p=&point;
    ContactVector* n=&normal;
    if(traceTriangle(line,&a,&b,&c,&p->vec,&n->vec,&time) && time<*fraction) {
        hit->point=p->xyz;
        hit->normal=n->xyz;
        const volatile Face* f=face;
        hit->target=f->material;
        setPart(hit->part,0);
        setPart(hit->source,0);
        setPart(hit->piece,0);
        *fraction=time;
        return true;
    }
    return false;
}

} }
