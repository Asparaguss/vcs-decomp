#include "traffic.hpp"
namespace clean_traffic {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
inline Wanted* wanted(){
    return &playerState()->wanted;
}
extern "C" void scheduleVehicles(Manager* m){
    if(escapeStreamLock)return;
    if(D_08bb41b0==1 || D_08bb41b0==2)return;
    requestImage(m,191,1,&policeBikeLabel);
    requestImage(m,119,1,&bikeCopLabel);
    if(playerState() && swatRequired(wanted())){
        requestImage(m,234,1,&enforcerLabel);
        requestImage(m,9,1,&swatLabel);
    }else{
        releasePriority(m,234);
        if(!imageReady(m,234))releasePriority(m,9);
    }
    if(playerState() && fbiRequired(wanted())){
        requestImage(m,193,1,&fbiCarLabel);
        requestImage(m,10,1,&fbiPedLabel);
    }else{
        releasePriority(m,193);
        if(!imageReady(m,193))releasePriority(m,10);
    }
    if(playerState() && armyRequired(wanted())){
        requestImage(m,246,1,&rhinoLabel);
        requestImage(m,218,1,&barracksLabel);
        requestImage(m,11,1,&armyPedLabel);
    }else{
        releasePriority(m,218);
        releasePriority(m,246);
        if(!imageReady(m,218) && !imageReady(m,246))releasePriority(m,11);
    }
    if(playerState() && policeHelis(wanted())>0)requestImage(m,261,1,&policeHeliLabel);
    else releasePriority(m,261);
    if(playerState() && viceRequired(wanted())){
        releasePriority(m,117);
        releasePriority(m,118);
        requestImage(m,204,1,0);
        if(!viceBlock){
            switch(viceIndex){
            case 0:case 1:case 2:case 3:
                requestImage(m,117,1,&viceLabel);
                requestImage(m,118,1,&viceLabel);
                break;
            default:break;
            }
        }
    }else{
        releasePriority(m,204);
        releasePriority(m,117);
        releasePriority(m,118);
    }
    if(escapeStreamLock)return;
    if(vehicleTimer<0){
        if(m->count<=m->limit){
            Vec pos;
            activePlayerPosition(&pos);
            Zone zone;
            readZone(collisionZones,&pos,&zone);
            int group=-1;
            int id=-1;
            int best=-1;
            // The common threshold check handles group zero, although this
            // particular selector starts with group one.
            for(int i=1;i<13;++i){
                if(vehicleGroupCounts[i] && vehicleScores[i]>best &&
                  ((i==0 && zone.field[i+1]>0)||(i>0 && zone.field[i+1]!=zone.field[i]))){
                    best=vehicleScores[i];
                    group=i;
                }
            }
            // Original data must provide an eligible group and valid area bit.
            id=chooseVehicle(group);
            if(!imageReady(m,id) && (model(id)->areas & (1u<<(collisionArea-1)))){
                requestImage(m,id,4,&ambientVehicleLabel);
                vehicleTimer=350;
            }
            vehicleScores[group]=0;
        }
    }else --vehicleTimer;
}
}
