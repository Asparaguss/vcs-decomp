#ifndef VCS_CLEAN_GEOMETRY_HPP
#define VCS_CLEAN_GEOMETRY_HPP
namespace vcs { namespace clean_geometry {
typedef unsigned char Byte;
typedef unsigned short Half;
typedef int Quad __attribute__((mode(V4SF)));
struct V3 { volatile float x,y,z; };
struct V4 { float x,y,z,w; };
union Point { Quad quad; V4 v; V3 xyz; };
struct Segment { Point a,b; };
struct Cache { Point a,b,c; Byte valid; };
struct Hit { V3 position; float depth; V3 normal; Byte first,piece,second,part; };
struct Face { Half i,j,k; Byte material,flags; };
typedef char CheckGeometry[(sizeof(Quad)==16 && sizeof(Point)==16 && sizeof(Face)==8 && sizeof(Hit)==32)?1:-1];
extern "C" {
bool traceTriangle(const Segment*,const Point*,const Point*,const Point*,Point*,Point*,float*);
bool intersectTriangle(const Segment*,const Byte*,const Face*,Hit*,float*);
void getCorners(const Face*,const Byte*,Point*,Point*,Point*);
bool cachedVerticalHit(const Point*,V3*,Cache*,float);
bool cacheTriangleHit(const Segment*,const Byte*,const Face*,Hit*,float*,Cache*);
}
} }
#endif
