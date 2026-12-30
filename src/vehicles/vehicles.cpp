#include "vehicles.hpp"
namespace clean_admission {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
extern "C" void clearZone(Manager* m){
    int i;
    if(m->zone!=-1){
        for(i=0;i<16;++i){
            // The scheduled-pedestrian array starts at manager +0x7c.
            // Applying i to the byte address first keeps SNC's operand order.
            reinterpret_cast<Byte*>(reinterpret_cast<U>(m)+i)[0x7c]=0;
            int id=zonePeds[m->zone].ids[i];
            if(id==-1)continue;
            releasePriority(m,id);
            releaseTexturePriority(m,id);
        }
    }
    requestImage(m,14,1,&basePedLabel);
    requestImage(m,35,1,&baseAltLabel);
    for(i=0;i<9;++i){
        if(zoneModels[i].ped!=-1){
            releasePriority(m,zoneModels[i].ped);
            releaseTexturePriority(m,zoneModels[i].ped);
        }
        if(zoneModels[i].alt!=-1){
            releasePriority(m,zoneModels[i].alt);
            releaseTexturePriority(m,zoneModels[i].alt);
        }
        if(zoneModels[i].vehicle!=-1){
            releasePriority(m,zoneModels[i].vehicle);
            releaseTexturePriority(m,zoneModels[i].vehicle);
        }
    }
    m->zone=-1;
    m->active=0;
    m->other=0;
}
extern "C" int rotateVehicle(Manager* m){
    int tried=0;
    int id;
    do{
        ++m->cursor;
        if(m->cursor==20)m->cursor=0;
        id=m->slots[m->cursor];
        if(++tried>20)return 0;
    }while(id==-1 || (entryAt(m,id)->flags&0x83) || model(id)->references>0 || !imageReady(m,id));
    releaseArchiveImage(m,id);
    return 1;
}
extern "C" int admitVehicle(Manager* m,int id){
    if(m->count<m->limit){
        int i;
        for(i=0;i<20;++i){
            if(m->slots[m->cursor]==-1)break;
            ++m->cursor;
            if(m->cursor==20)m->cursor=0;
        }
        ++m->count;
    }else{
        int victim=-1;
        for(int i=0;i<20;++i){
            int old=m->slots[m->cursor];
            if(old!=-1 && !(entryAt(m,old)->flags&0x83) && !model(old)->references){
                victim=old;
                break;
            }
            ++m->cursor;
            if(m->cursor==20)m->cursor=0;
        }
        if(victim!=-1){
            releaseArchiveImage(m,victim);
            ++m->count;
        }
        else{
            int freeSlot=emptyVehicleSlot(m);
            if(freeSlot==-1)return 0;
            m->cursor=freeSlot;
            ++m->count;
        }
    }
    m->slots[m->cursor]=id;
    ++m->cursor;
    if(m->cursor==20)m->cursor=0;
    Model* object=model(id);
    if(object->variant!=-1)setVehicleVariant(id,object->variant,object->parameter);
    return 1;
}
}
