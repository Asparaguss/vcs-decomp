#include "types.hpp"
namespace clean_containers {
using namespace clean_buckets;
struct RangeOwner { U prefix; const U* methods;Buffer buffer; };
struct Pair { U key,value; };
template<class T> struct Array { T *first,*end,*limit; };
struct Lists { U prefix;const U* methods; U fields[6];List before; Array<Pair> entries; List after; };
extern "C" {
extern void* service_08bb3460;
extern void* service_08bb3440;
extern const U vtable_08ba93d4[],vtable_08ba93c4[],vtable_08ba8f9c[],vtable_08ba8ffc[],vtable_08ba8fec[];
}
static inline void drop(Byte* p)
{
    if(p)releaseBytes(p);
}
template<class T> static inline void dropArray(T* self)
{
    if(self && self->first)drop(reinterpret_cast<Byte*>(self->first));
}
static inline void discardNodes(List* list)
{
    if(list){
        clearList(list);
        drop(reinterpret_cast<Byte*>(list->sentinel));
    }
}
static inline void dropList(List* list)
{
    if(list)discardNodes(list);
}

// The guest materializes a one-byte dispatch tag even for empty ranges.
struct Kind {};
template<class T> static inline void destroyRange(T* first,T* last,const Kind&){}
static inline void destroyRange(Pair* first,Pair* last,const Kind&)
{
    // The pair path advances one record at a time without an element call.
    for(Pair* p=first;p!=last;++p){}
}
template<class T> static inline void clean(T* first,T* last)
{
    const Kind& tag=Kind();
    destroyRange(first,last,tag);
}
template<class T> static inline void dropStorage(T* self)
{
    if(self){
        clean(self->first,self->end);
        dropArray(self);
    }
}
extern "C" {
void destroyDataService(RangeOwner* self,U flags)
{
    if(self){
        self->methods=vtable_08ba93d4;
        dropStorage(&self->buffer);
        if(self){
            self->methods=vtable_08ba93c4;
            service_08bb3460=0;
            if(self)self->methods=vtable_08ba8f9c;
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
void destroyBucketOwner(Set* self,U flags)
{
    if(self){
        if(self){
            clearBuckets(self);
            dropStorage(&self->nodes);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
void destroyLists(Lists* self,U flags)
{
    if(self){
        self->methods=vtable_08ba8ffc;
        dropList(&self->after);
        dropStorage(&self->entries);
        dropList(&self->before);
        if(self){
            self->methods=vtable_08ba8fec;
            service_08bb3440=0;
            if(self)self->methods=vtable_08ba8f9c;
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
