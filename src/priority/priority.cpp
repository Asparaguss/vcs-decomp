#include "priority.hpp"
namespace clean_priority {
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
inline Pending* pending(Link* p){
    return reinterpret_cast<Pending*>(reinterpret_cast<Byte*>(p)-reinterpret_cast<U>(&reinterpret_cast<Pending*>(0)->link));
}
extern "C" void releasePriority(Manager* m,int id){
    entryAt(m,id)->flags&=~1;
    if((id>=m->textures && id<m->animations || model(id)->type!=6) && !(entryAt(m,id)->flags&0x82)){
        if(imageReady(m,id)){
            if(!linked(entryAt(m,id)))appendIdle(m,entryAt(m,id));
        }else releaseArchiveImage(m,id);
    }
}
extern "C" void releaseTexturePriority(Manager* m,int id){
    int texture=model(id)->texture;
    // The manager is saved on the stack across the id conversion.
    Manager* volatile owner=m;
    int streamId=textureStreamId(texture);
    releasePriority(owner,streamId);
}
extern "C" int pendingTexture(Manager* m,int texture){
    for(Pending* p=reinterpret_cast<Pending*>(m->pending.next);p!=pending(&m->pending);p=reinterpret_cast<Pending*>(p->link.next)){
        int id=p->id;
        if(id!=-1 && id<m->textures){
            if(model(id)->texture==texture)return 1;
        }
    }
    return 0;
}
extern "C" int trimTextures(Manager* m,U bytes){
    Entry* next;
    for(Entry* p=reinterpret_cast<Entry*>(m->idle.next);p!=idle(&m->idle);p=next){
        int id=p-m->entries;
        next=reinterpret_cast<Entry*>(p->link.next);
        if(id>=m->textures && id<m->collisions){
            int index=textureIndex(m,id);
            if(!dictionaryReferences(index)&&!pendingTexture(m,index)){
                releaseArchiveImage(m,id);
                collectSpace(bytes,0);
                if(largestSpace(&collisionHeap)>=bytes)return 1;
            }
        }
    }
    return 0;
}
}
