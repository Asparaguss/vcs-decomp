#include "pressure.hpp"
namespace clean_pressure {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
inline int linked(Entry* entry){if(!entry->link.next)return 0;return 1;}
// Convert each circular list head into the enclosing node convention used
// for the end comparison. The end address is never dereferenced.
inline Pending* pending(Link* p){
    return reinterpret_cast<Pending*>(reinterpret_cast<Byte*>(p)-reinterpret_cast<U>(&reinterpret_cast<Pending*>(0)->link));
}
inline Entry* idle(Link* p){
    return reinterpret_cast<Entry*>(reinterpret_cast<Byte*>(p)-reinterpret_cast<U>(&reinterpret_cast<Entry*>(0)->link));
}
extern "C" void stopArchive(Manager* m){
    cancelUnprotected(m);
    clearEntityGrid(m);
    for(int id=0;id<modelCount;++id){
        if(model(id)){
            endMissionUse(m,id);
            endAmbientUse(m,id);
        }
    }
    purgeHighModels(m);
    m->locked=0;
}
extern "C" void updateArchive(Manager* m){
    if(D_08bb3e08|D_08bb3b81)return;
    if(!sceneManager)initSceneManager();
    updateWorld(sceneManager);
    requestVehicleSet(m);
    requestPedSet(m);
    requestAmbient(m);
    processImages(m,0,0);
}
// Cancel with the original ticket. The queue node remains linked.
extern "C" void cancelUnprotected(Manager* m){
    for(Pending* p=reinterpret_cast<Pending*>(m->pending.next);p!=pending(&m->pending);
        p=reinterpret_cast<Pending*>(p->link.next)){
        if(p->id!=-1){
            Entry* r=entryAt(m,p->id);
            if(r->status==3 && !(r->flags&0x83)){
                entryAt(m,p->id)->status=0;
                p->id=-1;
                cancelRead(p->ticket);
            }
        }
    }
}
extern "C" void purgeHighModels(Manager* m){
    for(int i=0;i<20;++i)evictVehicle();
    for(int id=400;id<m->textures;++id){
        if(imageReady(m,id)&&!model(id)->references){
            releaseArchiveImage(m,id);
            entryAt(m,id)->flags=0;
        }
    }
}
extern "C" void purgeIdleImages(Manager* m){
    for(int i=0;i<20;++i)evictVehicle();
    Entry* p=reinterpret_cast<Entry*>(m->idle.next);
    while(p!=idle(&m->idle)){
        int id=p-m->entries;
        p=reinterpret_cast<Entry*>(p->link.next);
        if(id<m->textures){
            if(!model(id)->references){
                releaseArchiveImage(m,id);
                p=reinterpret_cast<Entry*>(m->idle.next);
            }
        }else if(id<m->collisions){
            int index=textureIndex(m,id);
            if(!dictionaryReferences(index)&&!pendingTexture(m,index))
                releaseArchiveImage(m,id);
        }else if(id<m->animations){
            collisionIndex(m,id);
            releaseArchiveImage(m,id);
        }
    }
}
extern "C" void reserveImageSpace(Manager* m,U bytes){
    flushGraphics();
    while(largestSpace(&collisionHeap)<bytes){
        if(!evictUnused(m,0x83)){
            spatialFallback(m,bytes);
            break;
        }
        collectSpace(bytes,0);
    }
}
extern "C" int pendingAnimation(Manager* m,int anim){
    for(Pending* p=reinterpret_cast<Pending*>(m->pending.next);p!=pending(&m->pending);
        p=reinterpret_cast<Pending*>(p->link.next)){
        if(p->id!=-1 && p->id<m->textures && model(p->id)->animation()==anim)return 1;
    }
    return 0;
}
// Save next before release. A release can change the list.
extern "C" int scanAroundPlayer(Manager* m,Item** head,U bytes){
    Item* item=*head;
    while(item){
        Entity* entity=item->object;
        item=item->next;
        if((entity->flags&0x80000000u)||(entity->secondary&4)||!entity->instance)continue;
        int id=entity->model;
        if(linked(entryAt(m,id))){
            if(playerState()->owner==entity)continue;
            entity->release();
            if(!model(id)->references){
                releaseArchiveImage(m,id);
                collectSpace(bytes,0);
                if(largestSpace(&collisionHeap)>=bytes)return 1;
            }
        }
    }
    return 0;
}
extern "C" int scanOutsideView(Manager* m,Item** head,U bytes){
    Item* item=*head;
    while(item){
        Entity* entity=item->object;
        item=item->next;
        if((entity->flags&0x80000000u)||(entity->secondary&4)||!entity->instance ||
            (specialSphere(entity)&&!(entity->secondary&0x400)))continue;
        int id=entity->model;
        if(linked(entryAt(m,id))){
            entity->release();
            if(!model(id)->references){
                releaseArchiveImage(m,id);
                collectSpace(bytes,0);
                if(largestSpace(&collisionHeap)>=bytes)return 1;
            }
        }
    }
    return 0;
}
}
