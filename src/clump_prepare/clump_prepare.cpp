#include "clump_prepare.hpp"
namespace clean_prepare {
// Both a direct call and an Object visitor use this no-op callback.
extern "C" Object* identity_08a534f8(Object* value,int) { return value; }

extern "C" void prepareClumpMaterials(Object* object){
    Clump* clump=reinterpret_cast<Clump*>(object);
    FrameLink* end=&clump->levels;
    FrameLink* node=clump->levels.next;
    while(node!=end){
        Level* level=reinterpret_cast<Level*>(reinterpret_cast<Byte*>(node)-(unsigned)&((Membership*)0)->link);
        FrameLink* successor=node->next;
        prepareLevelMaterials(level);
        node=successor;
    }
}
extern "C" void prepareModel(void* model){
    identity_08a534f8(static_cast<Object*>(model),0);
    prepareLevelMaterials(static_cast<Level*>(model));
}
extern "C" void prepareClump(Object* object){
    visitModelObjects(object,identity_08a534f8,0);
    prepareClumpMaterials(object);
}
}
