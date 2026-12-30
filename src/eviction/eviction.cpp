#include "eviction.hpp"
namespace clean_evict {
inline Model* model(int id){
    return id<modelCount ? reinterpret_cast<Model*>(vcs::clean_collision::models[id]):0;
}
inline Pending* pending(Link* p){
    return reinterpret_cast<Pending*>(reinterpret_cast<Byte*>(p)-reinterpret_cast<U>(&reinterpret_cast<Pending*>(0)->link));
}
inline Entry* idle(Link* p){
    return reinterpret_cast<Entry*>(reinterpret_cast<Byte*>(p)-reinterpret_cast<U>(&reinterpret_cast<Entry*>(0)->link));
}
inline ModelManager* animationStore(){
    if(!modelManager)initModelManager();
    return modelManager;
}
// Stock uses a 64-entry retry scratch area. It assumes retry candidates have
// valid entries. The saved successor remains the iterator after a node is dropped.
extern "C" bool processImages(Manager* m,Byte block,Byte urgentOnly){
    int ids[64];
    U flags[64];
    m->processing=1;
    bool installed=false;
    bool empty;
    do{
        empty=true;
        int count=0;
        Pending* next;
        for(Pending* p=reinterpret_cast<Pending*>(m->pending.next);p!=pending(&m->pending);p=next){
            next=reinterpret_cast<Pending*>(p->link.next);
            int id=p->id;
            Entry* e=id<0 ? 0 : entryAt(m,id);
            if(!urgentOnly || (e && (e->flags&0x20))){
                empty=false;
                if(!p->image || !dependenciesReady(m,id)){
                    if(!p->image)delete p;
                    ids[count]=id;
                    flags[count]=e->flags;
                    ++count;
                    continue;
                }
                int result=0;
                if(block || readResult(p->ticket,&result)){
                    if(block)result=waitArchiveRead(p->ticket);
                    p->ticket=0;
                    setMovable(&collisionHeap,p->image,0);
                    if(!e){delete p;continue;}
                    int sectors=result>0 ? (result+2047)/2048 : 0;
                    if(sectors==e->sectors && installImage(m,id,static_cast<clean_images::Image*>(p->image))){
                        p->image=0;
                        delete p;
                        installed=true;
                    }else{
                        releaseArchiveImage(m,id);
                        ids[count]=id;
                        flags[count]=e->flags;
                        ++count;
                    }
                }
            }
        }
        for(int i=0;i<count;++i)requestImage(m,ids[i],flags[i],0);
    }while(block && !empty);
    m->processing=0;
    return installed;
}
extern "C" int evictPending(Manager* m,U mask){
    if(m->processing)return 0;
    for(Pending* p=reinterpret_cast<Pending*>(m->pending.next);p!=pending(&m->pending);p=reinterpret_cast<Pending*>(p->link.next)){
        int id=p->id;
        if(id<0)continue;
        if(entryAt(m,id)->flags&mask)continue;
        if(id<m->textures){
            releaseArchiveImage(m,id);
            processImages(m,0,0);
            return 1;
        }else if(id<m->collisions){
            int texture=textureIndex(m,id);
            if(!pendingTexture(m,texture)){
                releaseArchiveImage(m,id);
                processImages(m,0,0);
                return 1;
            }
        }else if(id<m->animations){
            releaseArchiveImage(m,id);
            processImages(m,0,0);
            return 1;
        }else{
            int animation=animationIndex(m,id);
            if(!pendingAnimation(m,animation)){
                releaseArchiveImage(m,id);
                processImages(m,0,0);
                return 1;
            }
        }
    }
    return 0;
}
extern "C" bool evictUnused(Manager* m,U mask){
    for(Entry* e=reinterpret_cast<Entry*>(m->idle.next);e!=idle(&m->idle);e=reinterpret_cast<Entry*>(e->link.next)){
        if(e->flags&mask)continue;
        if(!e->status)continue;
        int id=e-m->entries;
        if(id<m->textures){
            if(model(id)->references<=0){
                releaseArchiveImage(m,id);
                return true;
            }
        }else if(id<m->collisions){
            int texture=textureIndex(m,id);
            if(dictionaryReferences(texture)<=0 && !pendingTexture(m,texture)){
                releaseArchiveImage(m,id);
                return true;
            }
        }else if(id<m->animations){
            releaseArchiveImage(m,id);
            return true;
        }else{
            int animation=animationIndex(m,id);
            if(animationReferences(animationStore(),animation)<=0 && !pendingAnimation(m,animation)){
                releaseArchiveImage(m,id);
                return true;
            }
        }
    }
    // Keep the stock global read and second vehicle threshold test intact.
    if((m->count>=5 || (D_08bb194c && m->count>=5)) && rotateVehicle(m))return true;
    if(evictPending(m,mask))return true;
    for(int id=m->textures-1;id>0;--id){
        if(imageReady(m,id) && !(entryAt(m,id)->flags&mask) && !model(id)->references){
            releaseArchiveImage(m,id);
            return true;
        }
    }
    return false;
}
}
