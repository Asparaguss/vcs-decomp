#include "ferris.hpp"
namespace clean_ferris {
extern "C" void locateFerrisWheel(){
    Pool* p=objectPool;
    for(int i=0;i<12;i++)ferrisCabins[i]=0;
    ferrisWheel=0;
    // The full reverse scan keeps the lowest live matching index.
    int n=p->count;
    while(n--){
        Wheel* entry=p->at(n);
        if(entry && entry->model==ferrisModels->wheel)ferrisWheel=entry;
    }
}
extern "C" void releaseFerrisCabins(){
    if(!cabinsActive)return;
    if(cabinRequested){
        releaseStreamId(ferrisModels->cabin);
        cabinRequested=0;
    }
    for(int i=0;i<12;i++){
        cabinAngle[i]=0.f;
        cabinVelocity[i]=0.f;
        removeObject(ferrisCabins[i],1);
        deletingCabin=1;
        delete ferrisCabins[i];
        deletingCabin=0;
        ferrisCabins[i]=0;
    }
    cabinsActive=0;
}
}
