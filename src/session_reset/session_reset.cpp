#include "session_reset.hpp"
namespace clean_session {

extern "C" void resetSessionStreams(Session* s){
    s->active=0;
    purgeSession(s);
    purgeStreaming();
    removeHighModels();
    clearStreamingZone();
    requestById(0,1,0);
    preloadSession(s);
    resetSessionArea(s);
}

extern "C" void releaseSessionModels(Session* s){
    releaseStreamId(s->selectedModel);
    releaseStreamId(228);
    releaseStreamId(199);
    releaseStreamId(254);
    releaseStreamId(210);
    releaseStreamId(228);
    releaseStreamId(246);
    releaseStreamId(ferrisModels->extra[0]);
    releaseStreamId(ferrisModels->extra[1]);
    releaseStreamId(ferrisModels->extra[2]);
}

extern "C" void preloadSession(Session*){preloadCommon();}

extern "C" void purgeSession(Session*){
    clearSessionResources(resources());
    archiveIntention();
    cancelIdleReads();
    while(evictVehicle()){}
    while(evictPed()){}
    for(int i=0;i<400;++i){
        if(archiveContains(i) && streamReady(i) && !(streamFlags(i)&64)){
            if(streamFlags(i)&1)releaseStreamId(i);
            if(streamFlags(i)&2)releaseMissionModel(i);
            if(streamFlags(i)&128)releaseAmbientModel(i);
            setStreamFlags(i,streamFlags(i)&~1u);
            if(model(i)->type==6){while(evictVehicle()){}}
            else if(model(i)->type==7){while(evictPed()){}}
        }
    }
    dropUnprotectedBanks();
    archiveIntention();
    releaseStreamId(207);
    setStreamFlags(0,1);
    removeHighModels();
    purgeStreaming();
    archiveIntention();
    cancelIdleReads();
    compactAll(&collisionHeap);
    rebuildStorage();
    sessionFlag=0;
}

extern "C" void* allocatePosition(U size){return allocateImage(&positionHeap,size);}
extern "C" void releasePosition(void* p){releaseImage(&positionHeap,p);}

}
