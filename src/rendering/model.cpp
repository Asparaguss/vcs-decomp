#include "model.hpp"
namespace original {
// Use a signed element stride. Keeping count-1 at the call site lets SNC
// fold the subtraction into the field displacement for both limit loads.
#define MODEL_RANGE(model,index) (*reinterpret_cast<const float*>( \
    reinterpret_cast<const unsigned char*>(model)+int(sizeof(float))*(index) \
    +U(&((Model*)0)->ranges[0])))
// 08aae058, 08aae0ec and 08aae140. Restrict inputs to loaded model
// records, 1..3 levels and an in-range cut. The alternate flag changes
// both the first candidate and which boundary determines the last level.
extern "C" U chooseModel(const Model* m,float d){
    if(!m->models)return 0;
    int i=0;
    if(m->flags&8)i=m->flags&3;
    for(;i<m->count;++i)
        if(d<MODEL_RANGE(m,i)*sceneCamera.scale)return m->models[i];
    return 0;
}
extern "C" float drawLimit(const Model* m){
    int cut=m->flags&3;
    if(!cut || (m->flags&8))return MODEL_RANGE(m,m->count-1)*sceneCamera.scale;
    return MODEL_RANGE(m,cut-1)*sceneCamera.scale;
}
extern "C" U chooseDistant(const Model* m,float d){
    if(!m->models)return 0;
    int last=m->count-1;
    if((m->flags&3) && !(m->flags&8))last=(m->flags&3)-1;
    if(d<MODEL_RANGE(m,last)*sceneCamera.scale)return m->models[last];
    return 0;
}
#undef MODEL_RANGE
}
