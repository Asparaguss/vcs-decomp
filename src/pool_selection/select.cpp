#include "../ferris/ferris.hpp"
#include "../collision/collision_exact.hpp"
#include "../draw_queue/queues.hpp"

namespace clean_atomic {
extern "C" {
void createDistanceDrawQueue(DrawQueue* queue,U count);
void clearDistanceDrawQueue(DrawQueue* queue);
extern DrawQueue distanceQueue;
}
}
namespace clean_pool_selection {
using clean_ferris::Pool;
using clean_ferris::Wheel;
using clean_ferris::objectPool;
using clean_atomic::reserveArray;
using clean_atomic::distanceQueue;
using vcs::clean_collision::models;
using vcs::clean_collision::modelCount;
using vcs::clean_collision::Model;
extern "C" {
extern int selectedObjectCount;
extern Wheel** selectedObjects;
extern int batchCount_08bb44b0,batchCount_08bb44b4,batchCount_08bb44b8,batchCount_08bb44bc;
void collectMarkedObjects();
}

extern "C" void startPoolSelection(){
    createDistanceDrawQueue(&distanceQueue,40);
    collectMarkedObjects();
}

static inline Model* model(int id){
    return id<modelCount ? models[id] : 0;
}
extern "C" void collectMarkedObjects(){
    // Both passes require a nonnegative slot count, stable membership and live models.
    // The first allocation must succeed when the selected count is positive.
    // Selected entries borrow their objects. This one-time initializer produces a new array.
    Pool* p=objectPool;
    selectedObjectCount=0;
    int n=p->count;
    while(n--){
        Wheel* entry=p->at(n);
        if(entry && model(entry->model)->prefix[17])++selectedObjectCount;
    }
    n=p->count;
    selectedObjects=static_cast<Wheel**>(reserveArray(sizeof(Wheel*)*selectedObjectCount));
    unsigned out=0;
    while(n--){
        Wheel* entry=p->at(n);
        if(entry && model(entry->model)->prefix[17]){
            selectedObjects[out]=entry;
            ++out;
        }
    }
}

// The separate selection array survives this queue reset.
extern "C" void clearPoolSelection(){
    batchCount_08bb44b0=0;
    batchCount_08bb44b8=0;
    batchCount_08bb44bc=0;
    batchCount_08bb44b4=0;
    clearDistanceDrawQueue(&distanceQueue);
}
}
