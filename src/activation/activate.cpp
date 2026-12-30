#include "activate.hpp"
namespace clean_slots {
extern "C" void activateObjects(World* w){
    worldMarker(w);
    int i=0;
    Table* t=static_cast<volatile World*>(w)->table;
    for(;i<t->objects;++i){
        ObjectRow* r=t->list+i;
        if(r->object){
            setOption(w,r->key,0);
            r=static_cast<volatile World*>(w)->table->list+i;
            startObject(r->object,r->parameter);
            t=static_cast<volatile World*>(w)->table;
        }
    }
}
}
