#include "../clump_list/clump.hpp"
namespace clean_clump {
using clean_atomic::cloneLevel;
using clean_atomic::releaseLevel;
using clean_atomic::freeObject;
using clean_atomic::initialize_0895b9c8;
struct CopyContext {
    Object *source,*target;
    int success;
    Byte copyGeometry;
};
extern "C" {
void* reserveObject(unsigned);
int clumpDefaultDraw(Object*);
Object* beginClump();
Object* copyClumpLevel(Object*,int);
Object* releaseLevelCallback(Object*,int);
void clearClumpAnimations(Object*);
void releaseClumpTracks(void*,int);
int releaseFrameHierarchy(RenderFrame*);
RenderFrame* cloneFrameHierarchy(RenderFrame*);
void refreshFrameRoot(RenderFrame*);
int releaseClump(Object*);

int releaseClump(Object* self){
    if(reinterpret_cast<Clump*>(self)->animations){
        clearClumpAnimations(self);
        releaseClumpTracks(reinterpret_cast<Clump*>(self)->animations,3);
    }
    visitModelObjects(self,releaseLevelCallback,0);
    if(reinterpret_cast<Clump*>(self)->header.frame)releaseFrameHierarchy(static_cast<RenderFrame*>(reinterpret_cast<Clump*>(self)->header.frame));
    freeObject(reinterpret_cast<Byte*>(self));
    return 1;
}

Object* cloneActorClump(Object* self,int copyGeometry){
    CopyContext data;
    data.copyGeometry=Byte(copyGeometry);
    data.source=self;
    data.target=beginClump();
    if(!data.target)return 0;
    reinterpret_cast<Clump*>(data.target)->header.frame=cloneFrameHierarchy(static_cast<RenderFrame*>(reinterpret_cast<Clump*>(data.source)->header.frame));
    if(!reinterpret_cast<Clump*>(data.target)->header.frame){
        releaseClump(data.target);
        return 0;
    }
    data.success=1;
    visitModelObjects(data.source,copyClumpLevel,reinterpret_cast<int>(&data));
    refreshFrameRoot(static_cast<RenderFrame*>(reinterpret_cast<Clump*>(data.source)->header.frame));
    if(!data.success){
        releaseClump(data.target);
        return 0;
    }
    reinterpret_cast<Clump*>(data.target)->draw=reinterpret_cast<Clump*>(data.source)->draw;
    return data.target;
}

Object* copyClumpLevel(Object* object,int context){
    CopyContext* data=reinterpret_cast<CopyContext*>(context);
    Level* copy=static_cast<Level*>(cloneLevel(reinterpret_cast<Level*>(object),data->copyGeometry));
    if(!copy){
        data->success=0;
        return 0;
    }
    if(reinterpret_cast<Level*>(object)->header.frame){
        initialize_0895b9c8(copy,static_cast<RenderFrame*>(reinterpret_cast<Level*>(object)->header.frame)->root);
        attachClumpLevel(data->target,copy);
        return object;
    }
    releaseLevel(copy);
    return 0;
}

Object* beginClump(){
    Clump* result=0;
    Clump* storage=static_cast<Clump*>(reserveObject(sizeof(Clump)));
    if(storage){
        storage->header.type=2;
        storage->header.flags=storage->header.changes=0;
        FrameLink* head=&storage->levels;
        storage->header.frame=0;
        storage->levels.next=storage->levels.previous=head;
        result=storage;
    }
    // The creator resets the header unconditionally after allocation.
    result->header.type=2;
    result->header.flags=result->header.changes=0;
    result->header.frame=0;
    result->levels.next=result->levels.previous=&result->levels;
    result->draw=clumpDefaultDraw;
    result->alpha=255;
    result->animations=0;
    return reinterpret_cast<Object*>(result);
}
}
}
