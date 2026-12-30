#include "../player/player.hpp"
namespace clean_span {
typedef unsigned char Byte;
using clean_player::Vec;
struct Matrix {Vec right,forward,up,position;};
struct Target {Byte prefix[8];Matrix* transform;};
extern "C" float playerSpan;
inline const clean_player::Entity* active() {return clean_player::playerState();}
inline const Vec& position(const clean_player::Entity* m){return m->position;}
inline const Vec& position(const Matrix* m){return m->position;}
struct Point {
    float x,y;
    Point(){}
    Point& operator=(const Point& o){x=o.x;y=o.y;return *this;}
    Point(float x_,float y_):x(x_),y(y_){}
};
inline Point operator*(const Point& v,float s) {return Point(s*v.x,s*v.y);}
inline Point operator*(float s,const Point& v) {return v*s;}
inline Point operator-(const Point& v) {return Point(-v.x,-v.y);}
inline Point operator-(const Point& a,const Point& b) {return Point(a.x-b.x,a.y-b.y);}
inline Point operator+(const Point& a,const Point& b) {return Point(a.x+b.x,a.y+b.y);}
inline float dot(const Point& a,const Point& b) {return a.x*b.x+a.y*b.y;}

// 08b13748. Compare against both parallel boundaries in the XY plane.
// The four distinct player reads, scalar-first products, and negated <=
// tests preserve the original order, rounding and unordered comparisons.
// playerSpan starts at 0.15f. The XY projection of right is not normalized.
extern "C" int withinPlayerSpan(const Target* t) {
    Point target;
    target.x=position(t->transform).x;
    target.y=position(t->transform).y;
    float x=position(active()).x;
    float y=position(active()).y;
    Point centre(x,y);
    x=active()->right.x;
    y=active()->right.y;
    Point axis(x,y);
    Point origin=centre-playerSpan*axis;
    Point delta=target-origin;
    if(!(dot(delta,axis)<=0.f)) {
        origin=centre+playerSpan*axis;
        delta=target-origin;
        if(!(dot(delta,-axis)<=0.f))return 1;
    }
    return 0;
}
}
