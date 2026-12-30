#include "requests.hpp"
namespace clean_request {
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
inline World* world(){
    if(!sceneManager)initSceneManager();
    return sceneManager;
}
inline bool hasCells(World* w){return w->table!=0;}
inline int linked(Entry* entry){if(!entry->link.next)return 0;return 1;}
inline void unlink(Entry* e){
    e->link.next->previous=e->link.previous;
    e->link.previous->next=e->link.next;
    e->link.next=0;
}
inline void append(Link* head,Link* value){
    Link* previous=head->previous;
    value->next=head;
    value->previous=previous;
    head->previous->next=value;
    head->previous=value;
}
inline Pending* create(int id,U bytes){
    Pending* result=0;
    Pending* p=static_cast<Pending*>(reserveObject(sizeof(Pending)));
    if(p){
        makePending(p,id,bytes);
        result=p;
    }
    return result;
}
// Already resident requests still propagate dependencies. The deferred
// case adds a placeholder only. The normal case assigns its ticket first.
extern "C" void requestImage(Manager* m,int id,U flags,const char* label){
    if(id<m->textures && hasCells(world()) && lookupSubcell(world(),id,0))return;
    Entry* e=entryAt(m,id);
    if(!e || !e->sectors)return;
    if(linked(e)){
        unlink(e);
        if(!(flags&0x83))append(&idle(&m->idle)->link,&e->link);
    }
    e->flags|=flags;
    if(e->status){
        requestDependencies(m,id);
        return;
    }
    e->flags&=~0x28;
    e->flags|=flags;
    if(readDeferred()){
        Pending* p=create(id,0);
        append(&pending(&m->pending)->link,&p->link);
        return;
    }
    e->status=3;
    if(countLinks(&m->pending)>16)evictPending(m,0x83);
    U bytes=e->sectors*2048;
    reserveImageSpace(m,bytes);
    Pending* p=create(id,bytes);
    U file=m->file;
    seekImage(file,e->sector*2048,0);
    int delay=0;
    if(flags&0x20)delay=1;
    U ticket=0;
    if(id>=m->collisions && id<m->animations && !delay)delay=500;
    U asynchronous=1;
    if(!ticket)ticket=requestRead(file,p->image,bytes,delay,0,asynchronous);
    if(label)tagRead(ticket,label);
    else if(id<m->textures)tagRead(ticket,&modelLabel);
    else if(id<m->collisions)tagRead(ticket,&textureLabel);
    else if(id<m->animations)tagRead(ticket,&collisionLabel);
    else tagRead(ticket,&animationLabel);
    p->ticket=ticket;
    append(&pending(&m->pending)->link,&p->link);
    requestDependencies(m,id);
}
struct Cursor {
    Pending* node;
    Cursor(Pending* p):node(p){}
    bool operator==(const Cursor& other)const{return node==other.node;}
    bool operator!=(const Cursor& other)const{return !(*this==other);}
    Cursor& operator++(){node=reinterpret_cast<Pending*>(node->link.next);return *this;}
};
inline Cursor first(Manager* m){return Cursor(reinterpret_cast<Pending*>(m->pending.next));}
inline Cursor last(Manager* m){return Cursor(pending(&m->pending));}
// A live read remains linked under an invalid id after cancellation. A
// finished read has no ticket and can be dropped on the current thread.
extern "C" void releaseArchiveImage(Manager* m,int id){
    for(int i=0;i<20;++i){
        if(m->slots[i]==id){
            m->cursor=i;
            --m->count;
            m->slots[i]=-1;
            Vehicle* object=static_cast<Vehicle*>(model(id));
            if(object->variant!=-1)releaseVehicleVariant(id,object->variant);
            break;
        }
    }
    Entry* e=entryAt(m,id);
    if(!e->status){
        if(linked(e))unlink(e);
        return;
    }
    if(id>=m->animations && pendingAnimation(m,animationIndex(m,id)))return;
    if(e->status!=1){
        for(Cursor it=first(m);it!=last(m);++it){
            Pending* p=it.node;
            if(p->id==id){
                if(p->ticket){
                    p->id=-1;
                    cancelRead(p->ticket);
                }else delete p;
                break;
            }
        }
        e->status=0;
        return;
    }
    if(id<m->textures){
        model(id)->release();
        archiveLog(releaseFormat,id);
    }else if(id<m->collisions)detachDictionary(textureIndex(m,id));
    else if(id<m->animations)releaseCollisionBank(collisionIndex(m,id));
    else{
        releaseAnimations(animationStore(),animationIndex(m,id));
    }
    if(linked(e))unlink(e);
    e->status=0;
    int bytes=entryAt(m,id)->sectors*2048;
    adjustImageCharge(m,id,-bytes);
}
inline void* unpack(Image* image,U tag){
    Record record;
    Byte mode=0;
    record.kind=tag;
    record.info=0;
    record.value=openArea(&record,image,mode);
    return record.value;
}
inline int finish(Image* image){
    trimImage(&collisionHeap,image,image->bytes,0);
    int success=1;
    setMovable(&collisionHeap,image,true);
    return success;
}
// The separate receiveAnimation wrapper also refreshes on a rejected header.
extern "C" int decodeAnimation(Manager* m,Image* image,int id){
    const U tag=('a'<<24)|('n'<<16)|('i'<<8)|'m';
    U bytes=entryAt(m,id)->sectors*2048;
    if(image->tag!=tag || bytes<image->bytes || bytes<image->offset ||
       bytes<image->offset+image->count*4)return 0;
    void* data=unpack(image,tag);
    installAnimations(animationStore(),animationIndex(m,id),data,image);
    return finish(image);
}
}
