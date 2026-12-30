#include "named.hpp"
namespace clean_named {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
extern "C" void requestNamedImage(Manager* m,int id,const char* name,U flags){
    // The caller supplies a valid model ID. Player and cutscene name lists
    // have matching indices, each terminated by a pointer to an empty name.
    Model* info=model(id);
    U key=nameKey(name);
    U player=nameKey(&playerLabel);
    if(key==nameKey(&cutsceneLabel)){
        for(int i=0;cutsceneNames[i][0];++i){
            if(player==nameKey(playerNames[i])){
                name=cutsceneNames[i];
                break;
            }
        }
    }
    key=nameKey(name);
    int i=0;
    if(key==info->key){
        requestImage(m,id,flags,0);
        return;
    }
    if(playerNames[i][0])do {
        if(key==nameKey(playerNames[i])){
            requestImage(m,id,flags,0);
            return;
        }
        ++i;
    }while(playerNames[i][0]);
    if(info->references>0){
        int i=objectPool_08badef8->count;
        while(i-- && info->references>0){
            Ped* ped=objectPool_08badef8->at<Ped>(i);
            if(ped && ped->model==id && !keepPed(ped) && mayRemovePed(ped))removePed(ped);
        }
        i=objectPool_08badf08->count;
        while(i-- && info->references>0){
            Object* object=objectPool_08badf08->at<Object>(i);
            if(object && object->model==id && mayRemoveObject(object)){
                removeObject(object,1);
                unlinkObject(object);
                delete object;
            }
        }
    }
    U old=info->key;
    setModelName(info,name);
    // The old dictionary is retained only across release of the previous image.
    Model* previous=modelByKey(old,0);
    if(previous){
        int texture=previous->texture;
        if(texture!=-1 && textureSlots->get(texture)->dictionary){
            retainSlot(texture);
            releaseArchiveImage(m,id);
            decrementSlot(texture);
        }else releaseArchiveImage(m,id);
    }else releaseArchiveImage(m,id);
    int sectors;
    U sector;
    findArchiveEntry(archiveExtra(m),name,&sector,&sectors);
    clearModelTexture(info);
    if(findTextureSlot(name)==-1)setModelTexture(info,&genericLabel);
    else setModelTexture(info,name);
    m->entries[id].sector=sector;
    m->entries[id].sectors=sectors;
    m->entries[id].status=0;
    requestImage(m,id,flags,0);
}
}
