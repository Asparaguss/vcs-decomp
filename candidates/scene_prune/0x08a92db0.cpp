// 0x08a92db0: walk the ped, vehicle and object pools from the last slot to
// the first and prune stale references of every live entity.
#include "../../src/handles/pool.hpp"
#include "../../src/scene/scene_objects.hpp"
namespace clean_scene {
// Pool element sizes come from the per-slot stride in the original loops.
struct PedSlot:RemovedEntity {Byte rest[0xd10-0x4c];};
struct VehicleSlot:RemovedEntity {Byte rest[0x820-0x4c];};
struct ObjectSlot:RemovedEntity {Byte rest[0x220-0x4c];};
typedef char validSlots[sizeof(PedSlot)==0xd10 && sizeof(VehicleSlot)==0x820 && sizeof(ObjectSlot)==0x220?1:-1];
extern "C" void pruneReferences(RemovedEntity*);
extern "C" void pruneAllReferences_08a92db0()
{
    ObjectPool* peds=objectPool_08badef8;
    int i=peds->count;
    while(i--){
        PedSlot* ped=peds->at<PedSlot>(i);
        if(ped)pruneReferences(ped);
    }
    ObjectPool* vehicles=objectPool_08badefc;
    i=vehicles->count;
    while(i--){
        VehicleSlot* vehicle=vehicles->at<VehicleSlot>(i);
        if(vehicle)pruneReferences(vehicle);
    }
    ObjectPool* objects=objectPool_08badf08;
    i=objects->count;
    while(i--){
        ObjectSlot* object=objects->at<ObjectSlot>(i);
        if(object)pruneReferences(object);
    }
}
}
