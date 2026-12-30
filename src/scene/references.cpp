#include "scene_objects.hpp"
namespace clean_scene {
extern "C" Reference* freeReferences;
extern "C" void registerReference(RemovedEntity* self,RemovedEntity** slot)
{
    if(self->isType(1))return;
    Reference* ref=self->references;
    while(ref){
        if(ref->slot==slot)return;
        ref=ref->next;
    }
    if(freeReferences){
        Reference* ref=freeReferences;
        freeReferences=ref->next;
        ref->next=self->references;
        self->references=ref;
        ref->slot=slot;
    }
}
extern "C" void restoreReference(RemovedEntity* self,RemovedEntity** slot)
{
    Reference* next;
    if(self->references){
        Reference* ref=self->references;
        Reference** link=&self->references;
        while(ref){
            next=ref->next;
            if(ref->slot==slot){
                *link=next;
                ref->next=freeReferences;
                freeReferences=ref;
                return;
            }
            link=&ref->next;
            ref=next;
        }
    }
}
extern "C" void resolveReferences(RemovedEntity* self)
{
    if(self->isType(6))return;
    Reference* ref=self->references;
    while(ref){
        if(*ref->slot==self)*ref->slot=0;
        ref=ref->next;
    }
    if(self->references){
        Reference* tail=self->references;
        while(tail->next)tail=tail->next;
        tail->next=freeReferences;
        freeReferences=self->references;
        self->references=0;
    }
}
extern "C" void pruneReferences(RemovedEntity* self)
{
    Reference* ref=self->references;
    Reference** link=&self->references;
    while(ref){
        Reference* next=ref->next;
        if(*ref->slot!=self){
            *link=next;
            ref->next=freeReferences;
            freeReferences=ref;
            ref=next;
        }else{
            link=&ref->next;
            ref=next;
        }
    }
}
extern "C" bool sameCoordinates(const Offset* a,const Offset* b)
{
    return a->x==b->x && a->y==b->y && a->z==b->z;
}
extern "C" bool differentCoordinates(const Offset* a,const Offset* b)
{
    return !sameCoordinates(a,b);
}
}
