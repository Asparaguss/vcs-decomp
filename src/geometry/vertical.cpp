#include "geometry_exact.hpp"
namespace vcs { namespace clean_geometry {
// 088b1ab4. Invalid caches return immediately. Misses invalidate the cache.
extern "C" bool cachedVerticalHit(const Point* start,V3* result,Cache* cache,float endZ) {
    if(!cache->valid)return false;
    Segment ray;
    const volatile Point* top=start;
    ray.a.quad=top->quad;
    Quad lower=top->quad;
    Point* last=&ray.b;
    last->quad=lower;
    ray.b.v.z=endZ;
    Point point,normal;
    float fraction;
    const Point* left=&cache->b;
    const Point* right=&cache->c;
    Point* p=&point;
    if(traceTriangle(&ray,&cache->a,left,right,p,&normal,&fraction)) {
        *result=p->xyz;
        return true;
    }
    cache->valid=0;
    return false;
}
} }
