#include "scene_objects.hpp"
#include "../camera_core/view.hpp"
namespace clean_scene {
using clean_player::currentVehicle;
using clean_player::playerState;
extern "C" {
extern Reference* freeReferences;
extern Reference sceneReferences[800];
void resolveReferences(RemovedEntity*);
}
extern "C" void initReferences()
{
    freeReferences=sceneReferences;
    for(short i=0;i<800;++i){
        sceneReferences[i].next=&sceneReferences[i+1];
        sceneReferences[i].slot=0;
    }
    sceneReferences[799].next=0;
}
extern "C" void resolvePlayerReferences()
{
    if(currentVehicle())resolveReferences(reinterpret_cast<RemovedEntity*>(currentVehicle()));
    if(playerState())resolveReferences(reinterpret_cast<RemovedEntity*>(playerState()));
}
}
