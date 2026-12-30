#include "geometry_fields.hpp"
namespace clean_geometry {
extern "C" void retainClumpInstances(Object* object){
    visitModelObjects(object,reinterpret_cast<ModelVisitor>(retainInstance),0);
}
extern "C" void dropClumpInstances(Object* object){
    visitModelObjects(object,reinterpret_cast<ModelVisitor>(dropInstance),0);
}
extern "C" void* retainGeometry(void* data,int){
    Level* level=static_cast<Level*>(data);
    Table* table=&level->geometry->materials;
    for(int i=0;i<table->count;++i){
        Entry* entry=table->elements[i];
        if(entry->owner){
            retainField(&entry->owner,2,1);
            entry=table->elements[i];
        }
        Attachment*& slot=entry->attachment;
        if(slot && slot->flags)
            retainField(&slot->flags,2,1);
    }
    return data;
}
extern "C" void* releaseGeometry(void* data,int){
    Level* level=static_cast<Level*>(data);
    Table* table=&level->geometry->materials;
    for(int i=0;i<table->count;++i){
        Entry* entry=table->elements[i];
        if(entry->owner){
            forgetField(&entry->owner,2);
            entry=table->elements[i];
        }
        Attachment*& slot=entry->attachment;
        if(slot && slot->flags)
            forgetField(&slot->flags,2);
    }
    return data;
}
extern "C" void retainClumpGeometry(Object* object){
    visitModelObjects(object,reinterpret_cast<ModelVisitor>(retainGeometry),0);
}
extern "C" void releaseClumpGeometry(Object* object){
    visitModelObjects(object,reinterpret_cast<ModelVisitor>(releaseGeometry),0);
}
}
