#include "objects.hpp"
namespace clean_slots {
extern "C" int findObject(World* w,U name){
    worldMarker(w);
    int i;
    for(i=0;i<w->table->objects;++i){
        if(w->table->list[i].object && name==w->table->list[i].name){
            ObjectPool* p=objectPool;
            return objectToHandle(p,w->table->list[i].object);
        }
    }
    return -1;
}

// Stop at the next live name after a change. Null entries do not end a run.
extern "C" void chooseObjects(World* w,U name,U variant){
    int matched=0;
    worldMarker(w);
    int i;
    for(i=0;i<w->table->objects;++i){
        if(w->table->list[i].object){
            if(name==w->table->list[i].name){
                if(!variant){
                    setOption(w,w->table->list[i].key,0);
                    startObject(w->table->list[i].object,w->table->list[i].parameter);
                    matched=1;
                }else if(w->table->list[i].variant==variant){
                    setOption(w,w->table->list[i].key,variant);
                    startObject(w->table->list[i].object,w->table->list[i].other);
                    matched=1;
                }
            }else if(matched==1){
                worldMarker(w);
                return;
            }
        }
    }
}
}
