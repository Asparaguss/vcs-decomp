#include "../radar/sprite.hpp"

namespace clean_radar {
struct Radar;
extern "C" unsigned leaf_0880ca68(Byte*);
extern "C" void* copyList(void*,const void*,unsigned);

extern "C" float radarEdgeDistance(const Point*,int);

static inline Point* wrap(Point* next,Point* end,Point* start)
{
    if(next==end)return start;
    return next;
}

static inline void assign(Point* dest,const Point* src)
{
    dest->x=src->x;
    dest->y=src->y;
}
static inline void intersect(Point* dest,const Point* a,const Point* b,float t)
{
    dest->x=a->x+(b->x-a->x)*t;
    dest->y=a->y+(b->y-a->y)*t;
}

// Input is an ordered convex quad. Output and scratch storage alternate.
extern "C" int clipRadarQuad(Radar*,Point* out,const Point* quad)
{
    Point scratch[17];
    Point* result=out;
    int count=4;
    bool clipped=false;
    for(unsigned i=0;i!=count;++i){
        assign(result+i,quad+i);
        if(!leaf_0880ca68(reinterpret_cast<Byte*>(result+i)))clipped=true;
    }
    if(!clipped)return count;
    Point* spare=scratch;
    for(int edge=0;edge!=4;++edge){
        Point* temp=spare;
        spare=result;
        result=temp;
        Point* dest=result;
        Point* end=spare+count;
        Point* src=spare;
        while(src!=end){
            Point* a=src;
            ++src;
            Point* b=wrap(src,end,spare);
            float da=radarEdgeDistance(a,edge);
            float db=radarEdgeDistance(b,edge);
            bool outsideA=da<0.0f;
            bool outsideB=db<0.0f;
            if(outsideA && outsideB){
                // Reject the whole edge.
            }else if(!outsideA && outsideB){
                float t=da/(da-db);
                assign(dest,a);
                ++dest;
                intersect(dest++,a,b,t);
            }else if(outsideA && !outsideB){
                float t=da/(da-db);
                intersect(dest,a,b,t);
                ++dest;
            }else if(!outsideA && !outsideB){
                assign(dest++,a);
            }
        }
        count=dest-result;
        if(count<3)return 0;
    }
    if(result!=out)copyList(out,result,count*sizeof(Point));
    return count;
}
}
