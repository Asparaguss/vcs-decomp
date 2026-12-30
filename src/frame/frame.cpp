#include "frame.hpp"
extern "C" RenderFrame* markFrame(RenderFrame* f){
    f->root->changes|=1;
    f->changes|=2;
    return f;
}

// 0897317c. Detach first, even if the caller passes the same parent.
extern "C" void initializeBase_0897317c(void* data,RenderFrame* f){
    AttachedObject* obj=static_cast<AttachedObject*>(data);
    if(obj->parent){
        obj->link.previous->next=obj->link.next;
        obj->link.next->previous=obj->link.previous;
    }
    obj->parent=f;
    if(f){
        obj->link.next=f->attached.next;
        obj->link.previous=&f->attached;
        f->attached.next->previous=&obj->link;
        f->attached.next=&obj->link;
        markFrame(f);
    }
}
