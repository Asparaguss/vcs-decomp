#include "dependencies.hpp"
namespace clean_deps {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
inline int linked(Entry* entry){if(!entry->link.next)return 0;return 1;}
inline Entry* idle(Link* p){
    return reinterpret_cast<Entry*>(reinterpret_cast<Byte*>(p)-reinterpret_cast<U>(&reinterpret_cast<Entry*>(0)->link));
}
inline void appendIdle(Manager* m,Entry* e){
    Link* head=&idle(&m->idle)->link;
    Link* previous=head->previous;
    e->link.next=head;
    e->link.previous=previous;
    head->previous->next=&e->link;
    head->previous=&e->link;
}
extern "C" void requestDependencies(Manager* m,int id){
    if(id<m->textures){
        Model* object=model(id);
        int texture=object->texture;
        if(texture!=-1)requestTexture(texture,entryAt(m,id)->flags);
        int animation=object->animation();
        if(animation!=-1)requestAnimation(animation,(entryAt(m,id)->flags&0x20)|4);
    }
}
extern "C" bool dependenciesReady(Manager* m,int id){
    if(id>=0 && id<m->textures){
        Model* object=model(id);
        int texture=object->texture;
        if(texture!=-1){
            Entry* e=entryAt(m,m->textures+texture);
            if(e && e->sectors && !imageReady(m,m->textures+texture))return false;
        }
        int animation=object->animation();
        if(animation!=-1 && !imageReady(m,m->animations+animation))return false;
    }
    return true;
}
extern "C" void endMissionUse(Manager* m,int id){
    if(id<m->total){
        if(!(entryAt(m,id)->flags&2))goto clearMission;
    }else return;
    archiveLog(missionFormat,id);
clearMission:
    entryAt(m,id)->flags&=~2;
    bool vehicle=false;
    if(id<m->textures)vehicle=model(id) && model(id)->type==6;
    if((id>=m->textures && id<m->collisions || !vehicle) && !(entryAt(m,id)->flags&0x81)){
        if(imageReady(m,id)){
            if(!linked(entryAt(m,id)))appendIdle(m,entryAt(m,id));
        }else releaseArchiveImage(m,id);
    }
    if(id<m->textures){
        id=model(id)->texture;
        if(id!=-1){
            endMissionUse(m,textureId(m,id));
            // Invalidate the consumed local id after recursion. SNC otherwise
            // converts the recursive stock call into a backward branch.
            id=-1;
        }
    }
}
extern "C" void endAmbientUse(Manager* m,int id){
    if(entryAt(m,id)->flags&0x80)archiveLog(ambientFormat,id);
    entryAt(m,id)->flags&=~0x80;
    if((id>=m->textures && id<m->collisions || model(id)->type!=6) && !(entryAt(m,id)->flags&3)){
        if(imageReady(m,id)){
            if(!linked(entryAt(m,id)))appendIdle(m,entryAt(m,id));
        }else releaseArchiveImage(m,id);
    }
    if(id<m->textures){
        id=model(id)->texture;
        if(id!=-1){
            endAmbientUse(m,textureId(m,id));
            // Invalidate the consumed local id after recursion. SNC otherwise
            // converts the recursive stock call into a backward branch.
            id=-1;
        }
    }
}
}
