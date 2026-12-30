#include "preview_stream.hpp"
using namespace clean_preview;
extern "C" void closePreview(Preview* p,U flags){
    if(p){
        clearPreview(p);
        p->owner=0;
        if(flags&1)freeObject(reinterpret_cast<Byte*>(p));
    }
}
extern "C" void queuePreview(Preview* p,int index){
    if(!p->actor)return;
    p->next=index;
    p->since=seconds();
}
extern "C" void selectPreview(Preview* p,int index){
    if(!p->actor)return;
    previewSelection=index;
    p->waiting=1;
    cancelIdleReads();
    if(findModelByName(previewChoices[previewSelection].name,&p->model) && p->model){
        if(p->actor->model==p->model)p->waiting=0;
        else if(!streamReady(p->model))requestById(p->model,4,0);
    }else requestNamedModel(p->model,previewChoices[previewSelection].name,4);
    p->pending=p->model;
    p->selected=previewSelection;
}
extern "C" void clearPreview(Preview* p){
    if(!p->actor)return;
    if(p->actor->instance)p->actor->release();
    delete p->actor;
    p->actor=0;
    p->waiting=0;
    cancelIdleReads();
}
static inline void stance(Actor* p,int code){p->stance=code;}
extern "C" void pollPreview(Preview* p){
    if(!p->actor)return;
    while(evictPed()){}
    for(U i=0;i<400;++i){
        if(int(i)!=p->model && archiveContains(i) && streamReady(i) && !(streamFlags(i)&0x43)
                && !model(i)->references && model(i)->type==7)
            removeArchiveEntry(i);
    }
    pollStreaming();
    if(p->next>=0 && (p->pending<0 || streamReady(p->pending))){
        selectPreview(p,p->next);
        p->next=-1;
    }
    if(p->waiting && p->model!=p->actor->model && streamReady(p->model) &&
            (p->since==0.0f || seconds()-p->since>0.5f)){
        if(p->actor->instance)p->actor->release();
        streamFlags(p->model);
        p->actor->model=-1;
        p->actor->setModel(p->model);
        if(!previewChoices[p->selected].alternate)stance(p->actor,39);
        else stance(p->actor,47);
        p->waiting=0;
    }
    p->angle+=D_08bb3b60*0.5f;
    if(p->angle>360.0f)p->angle-=360.0f;
}
