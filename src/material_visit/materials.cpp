#include "../atomic_level/level.hpp"
namespace clean_atomic {
typedef Entry* (*MaterialCallback)(Entry*,void*);
extern "C" {
    U readWord_0881dcc4(const U*);
// 0881dccc. Snapshot the length. Reload the table after each callback.
Geometry* visitLevelMaterials(Geometry* g,MaterialCallback visit,void* context)
{
    int count=int(readWord_0881dcc4(reinterpret_cast<U*>(g)));
    for(int i=0;i<count;++i){
        Entry* item=g->materials.elements[i];
        Entry* result=visit(item,context);
        if(!result)return g;
    }
    return g;
}
}
}
