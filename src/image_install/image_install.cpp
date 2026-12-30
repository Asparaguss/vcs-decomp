#include "image_install.hpp"
namespace clean_install {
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
extern "C" int installImage(Manager* m,int id,Image* image){
    Entry* e=entryAt(m,id);
    U bytes=e->sectors*2048;
    Byte mode=0;
    // Restore the image tag before the category-specific format check.
    image->tag^=0x55555555u;
    image->id=id;
    int result;
    if(id<m->textures)result=receiveModel(m,id,image,mode);
    else if(id<m->collisions)result=receiveTexture(m,id,image,mode);
    else if(id<m->animations){
        int collisionMode=mode;
        result=receiveCollision(m,id,image,collisionMode);
    }
    else result=receiveAnimation(m,id,image,mode);
    if(!result)return 0;
    Byte previous=e->status;
    Byte ready=1;
    e->status=ready;
    if(linked(e)){
        e->link.next->previous=e->link.previous;
        e->link.previous->next=e->link.next;
        e->link.next=0;
    }
    if(id<m->textures){
        Byte type=model(id)->type;
        if(type==6){
            // A rejected vehicle keeps its prior status and incurs no byte charge.
            if(!admitVehicle(m,id)){e->status=previous;return 0;}
        }else if(type!=7 && !(e->flags&0x83))appendIdle(m,e);
    }else if(!(e->flags&1))appendIdle(m,e);
    adjustImageCharge(m,id,bytes);
    return ready;
}
}
