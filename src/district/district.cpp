#include "district.hpp"
namespace clean_district {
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
extern "C" void enterArchiveArea(Manager* m,const Vec* pos){
    int area=detectArea(collisionZones,pos);
    if(!area)area=collisionArea;
    collisionArea=area;
    updateSceneArea(world(),pos);
    applyCollisionArea(collision());
    cancelUnprotected(m);
    bool blocked=false;
    streamBlock=blocked;
    clearEntityGrid(m);
    refreshAreaModels();
    if(!D_08bb194c){
        prepareVehicles(pos);
        for(int i=0;i<5;++i)requestZoneVehicle(m,pos);
    }
    schedulePeds(m,pos);
    if(!service()->blocked)focusCollisionBanks(pos,0);
    processImages(m,true,false);
    if(!escapeStreamLock){
        if(!areaServiceReady){
            areaServiceReady=1;
            initAreaService(&areaService);
            registerCleanup(areaCleanup.fields);
        }
        writeByte_0882e9ac(&areaService,0);
    }
}
extern "C" void clearEntityGrid(Manager* m){
    for(int x=0;x<50;++x){
        for(int y=0;y<50;++y){
            clearEntityList(m,&entityGrid[x+y*50].heads[0]);
            clearEntityList(m,&entityGrid[x+y*50].heads[1]);
            clearEntityList(m,&entityGrid[x+y*50].heads[3]);
            clearEntityList(m,&entityGrid[x+y*50].heads[4]);
            clearEntityList(m,&entityGrid[x+y*50].heads[12]);
            clearEntityList(m,&entityGrid[x+y*50].heads[13]);
        }
    }
}
extern "C" void requestZoneVehicle(Manager* m,const Vec* pos){
    if(!escapeStreamLock){
        Zone zone;
        readZone(collisionZones,pos,&zone);
        requestImage(m,chooseVehicle(chooseGroup(&zone)),4,&zoneVehicleLabel);
    }
}
// Save the successor before the virtual release, since releasing the current
// entity may unlink it from this list.
extern "C" void clearEntityList(Manager*,Item** list){
    Item* p=*list;
    while(p){
        Entity* e=p->object;
        p=p->next;
        if((e->flags&0x80000000u) || (e->secondary&4))continue;
        e->release();
    }
}
extern "C" void requestPedSet(Manager* m){
    if(!cellIdle(world()))pedDelay=3;
    else if(pedDelay)--pedDelay;
    if(!pedDelay && !m->locked && !service()->blocked && countLinks(&m->pending)<5 &&
        !streamBlock && !D_08bb194c){
        scheduleVehicles(m);
        Vec pos;
        activePlayerPosition(&pos);
        schedulePeds(m,&pos);
    }
}
extern "C" void requestAmbient(Manager*){
    if(service()->blocked)return;
    if(playerTable[0].alternate){
        Vec pos;
        activePlayerPosition(&pos);
        updatePlayerBanks(&pos);
        focusCollisionBanks(&playerTable[0].alternate->position,0);
    }else{
        Vec pos;
        activePlayerPosition(&pos);
        focusCollisionBanks(&pos,0);
    }
}
}
