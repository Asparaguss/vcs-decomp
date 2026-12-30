#include "transition.hpp"
namespace clean_transition {
inline World* world(){
    if(!sceneManager)initSceneManager();
    return sceneManager;
}
inline Service* service(){
    if(!service_08bb345c)createService_08b66dbc();
    return service_08bb345c;
}
inline Collision* collision(){
    if(!service_08bb3440)createService_08b65a54();
    return service_08bb3440;
}
extern "C" void requestVehicleSet(Manager* m){
    if(service()->blocked)return;
    unsigned area=collisionZones->area;
    if(!escapeStreamLock && area && collisionArea!=area){
        bool special=(area==3 || collisionArea==3);
        pauseStreaming();
        collisionArea=area;
        setTransitionMode(&service_08bb3bb8,2);
        setTransitionLevel(&service_08bb3bb8,0);
        empty_0898b4f0();
        if(!special && !m->enabled && !D_08bad07f){
            callWithObject_08a05efc(&service_08bb3bb8);
            displayArea(areaNames[collisionArea]);
            applyCollisionArea(collision());
            if(collisionArea)refreshTransition(currentTransition());
        }
        streamArea(world(),collisionArea,1);
        drainStreaming(0);
        resumeStreaming();
        setTransitionMode(&service_08bb3bb8,1);
        setTransitionLevel(&service_08bb3bb8,127);
    }
}
}
