#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void* reserveArray(U);
}
namespace clean_resource_owner {
using clean_heap::Byte;
using clean_heap::reserveArray;
struct CountedRows {
    Byte* elements;
    int count;
};
struct Limits { float left,right,bottom,top; };
typedef char validLayout[sizeof(Limits)==16 && sizeof(CountedRows)==8?1:-1];
static inline Limits* limits(CountedRows* self){
    return reinterpret_cast<Limits*>(self->elements);
}

// The constructor takes a fresh owner. A selected level requires 64 writable bytes.
extern "C" void configureBounds(CountedRows*,int);
extern "C" CountedRows* initBounds(CountedRows* self,int level){
    self->elements=0;
    self->count=0;
    configureBounds(self,level);
    return self;
}

struct Target;
// Only the first three lanes are initialized. The receiver reads X and Y.
struct Point { float x,y,z,pad; };
extern "C" void submitRegion_0880d230(Target*,const Point*,const Point*);
extern "C" void visitBounds(CountedRows* self,Target* target){
    Limits* row=limits(self);
    if(!row)return;
    // The target may update the count. The backing array remains stable.
    for(int i=0;i<self->count;++i,++row){
        Point corners[2];
        corners[0].x=row->left;
        corners[0].y=row->bottom;
        corners[0].z=0.0f;
        corners[1].x=row->right;
        corners[1].y=row->top;
        corners[1].z=0.0f;
        for(int j=0;j<2;++j){
            if(corners[j].x==-2000.0f)corners[j].x=3000.0f;
            if(corners[j].x==1300.0f)corners[j].x=-3000.0f;
            if(corners[j].y==1800.0f)corners[j].y=3000.0f;
            if(corners[j].y==-1800.0f)corners[j].y=-3000.0f;
        }
        submitRegion_0880d230(target,&corners[0],&corners[1]);
    }
}

extern "C" void configureBounds(CountedRows* self,int level){
    // Owners with existing storage must release it before reconfiguration.
    switch(level){
    case 0:
        self->count=4;
        self->elements=static_cast<Byte*>(reserveArray(sizeof(Limits)*self->count));
        limits(self)[0].left=-157.0f;
        limits(self)[0].right=1300.0f;
        limits(self)[0].bottom=771.0f;
        limits(self)[0].top=1800.0f;
        limits(self)[1].left=-350.0f;
        limits(self)[1].right=1300.0f;
        limits(self)[1].bottom=0.0f;
        limits(self)[1].top=limits(self)[0].bottom+0.5f;
        limits(self)[2].left=-715.0f;
        limits(self)[2].right=1300.0f;
        limits(self)[2].bottom=-806.0f;
        limits(self)[2].top=limits(self)[1].bottom+0.5f;
        limits(self)[3].left=-500.0f;
        limits(self)[3].right=1300.0f;
        limits(self)[3].bottom=-1800.0f;
        limits(self)[3].top=limits(self)[2].bottom+0.5f;
        break;
    case 1:
        self->count=4;
        self->elements=static_cast<Byte*>(reserveArray(sizeof(Limits)*self->count));
        limits(self)[0].left=-2000.0f;
        limits(self)[0].right=120.0f;
        limits(self)[0].bottom=771.0f;
        limits(self)[0].top=1800.0f;
        limits(self)[1].left=-2000.0f;
        limits(self)[1].right=-350.0f;
        limits(self)[1].bottom=0.0f;
        limits(self)[1].top=limits(self)[0].bottom+0.5f;
        limits(self)[2].left=-2000.0f;
        limits(self)[2].right=-150.0f;
        limits(self)[2].bottom=-806.0f;
        limits(self)[2].top=limits(self)[1].bottom+0.5f;
        limits(self)[3].left=-2000.0f;
        limits(self)[3].right=-430.0f;
        limits(self)[3].bottom=-1800.0f;
        limits(self)[3].top=limits(self)[2].bottom+0.5f;
        break;
    default:
        break;
    }
}
}
