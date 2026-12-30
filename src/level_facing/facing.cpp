#include "../level_draw/part_view.hpp"
namespace clean_atomic {
extern "C" {
extern Vec* eyePoint;
float partFacing(const Matrix* part,const Matrix* clump,int flags)
{
    Vec delta;
    difference(delta,part->position,*eyePoint);
    float depth;
    if(flags&0x30){depth=dot(delta,clump->forward);goto checkDirection;}
    if(flags&0x0c){depth=dot(delta,clump->right);goto checkDirection;}
    depth=0.0f;
checkDirection:
    if(flags&0x24)depth=-depth;
    if(flags&0x600){
        // At least one of the two masks must be set. Test 0x200 first if both are set.
        float extra;
        if(flags&0x200)extra=-dot(delta,clump->forward);
        else if(flags&0x400)extra=dot(delta,clump->forward);
        if(depth<0.0f && extra<0.0f)depth+=extra;
        if(depth>0.0f && extra>0.0f)depth+=extra;
    }
    return depth;
}
}
}
