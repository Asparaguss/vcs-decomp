#include "level.hpp"
#include "../collision/collision_exact.hpp"
#include "../frame/frame.hpp"

namespace clean_atomic {
using vcs::clean_collision::retainField;
using vcs::clean_collision::forgetField;
using vcs::clean_collision::models;
using vcs::clean_collision::modelCount;
extern "C" {
void freeArray(Byte*);
Table* clearTable(Table*);

Geometry* setLevelSkin(Geometry* geometry,Skin* skin){
    geometry->skin=skin;
    return geometry;
}

Geometry* addLevelGeometryRef(Geometry* geometry){
    ++geometry->references;
    return geometry;
}

// setLevelGeometry already decrements the final reference before this call.
// The increment is observable by the nested material release path.
int destroyGeometry(Geometry* geometry){
    ++geometry->references;
    clearTable(&geometry->materials);
    freeArray(reinterpret_cast<Byte*>(geometry));
    return 1;
}

// This path is used during destruction and leaves the object's own fields
// untouched. Reparenting a live instance uses initializeBase_0897317c.
void detachLevelFrame(void* data){
    AttachedObject* object=static_cast<AttachedObject*>(data);
    if(object->parent){
        object->link.previous->next=object->link.next;
        object->link.next->previous=object->link.previous;
    }
}

void* retainInstance(void* data,int){
    Level* level=static_cast<Level*>(data);
    retainField(&level->geometry,2,1);
    return level;
}

void* dropInstance(void* data,int){
    Level* level=static_cast<Level*>(data);
    forgetField(&level->geometry,2);
    return level;
}

void setLevelModel(Level* level,void* model){
    int i;
    if(model){
        for(i=0;i<9000;++i){
            if(model==(i<modelCount ? models[i] : 0)){
                level->model=short(i);
                return;
            }
        }
    }
    level->model=-1;
}
}
}
