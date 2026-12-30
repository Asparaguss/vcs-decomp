#include "../clump_list/clump.hpp"
namespace clean_clump {
extern "C" {

Object* visitModelObjects(Object* self,ModelVisitor visitor,int context){
    Clump* clump=reinterpret_cast<Clump*>(self);
    FrameLink* end=&clump->levels;
    FrameLink* node=clump->levels.next;
    while(node!=end){
        Object* level=reinterpret_cast<Object*>(reinterpret_cast<Byte*>(node)-(unsigned)&((Membership*)0)->link);
        // A visitor can release or detach this level.
        FrameLink* successor=node->next;
        if(!visitor(level,context))return self;
        node=successor;
    }
    return self;
}

Object* attachClumpLevel(Object* self,Level* level){
    Clump* clump=reinterpret_cast<Clump*>(self);
    Membership* entry=reinterpret_cast<Membership*>(level);
    entry->link.next=clump->levels.next;
    entry->link.previous=&clump->levels;
    clump->levels.next->previous=&entry->link;
    clump->levels.next=&entry->link;
    entry->owner=self;
    return self;
}

Object* detachClumpLevel(Object* self,Level* level){
    Membership* entry=reinterpret_cast<Membership*>(level);
    FrameLink* after=entry->link.next;
    entry->link.previous->next=after;
    after->previous=entry->link.previous;
    entry->owner=0;
    return self;
}
}
}
