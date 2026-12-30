#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" {
void releaseImage(Heap*,Byte*);
void freeObject(Byte*);
void releaseBytes(Byte*);
}
}
namespace clean_teardown {
using namespace clean_heap;
// These are prefix views. The receiver calls its embedded member at +164.
struct Component { U prefix[9]; const U* methods; };
struct Receiver { U prefix;const U* methods;Byte payload[156];Byte memberStart; };
struct RawData { Byte *first,*end,*limit; };
struct Pair { U key,value; };
struct Label { U count;char* data;U index; };
template<class T> struct Array { T *first,*end,*limit; };
struct LabelOwner { U prefix;const U* methods;U tag;Array<Label> labels;Array<Pair> entries;RawData extra; };
struct Plain {};
struct Objects {};
extern "C" {
extern char emptyText;
extern void* service_08bb3458;
extern void* service_08bb3468;
void finishReceiver_0886f9a0(void*,U);
void destroyObject_08990464(void*,U);
extern const U vtable_08ba5060[],vtable_08ba5810[],vtable_08ba93f4[],vtable_08ba93e4[],vtable_08ba8f9c[];
extern const U vtable_08ba947c[],vtable_08ba946c[];

void destroyComponent(Component* self,U flags)
{
    if(self){
        self->methods=vtable_08ba5060;
        if(self)self->methods=vtable_08ba5810;
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
void destroyPlain(Byte* self,U flags)
{
    if(self && (flags&1))freeObject(self);
}
void destroyReceiver(Receiver* self,U flags)
{
    if(self){
        self->methods=vtable_08ba93f4;
        finishReceiver_0886f9a0(&self->memberStart,2);
        if(self){
            self->methods=vtable_08ba93e4;
            service_08bb3458=0;
            if(self)self->methods=vtable_08ba8f9c;
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
void destroyPart(Byte* self,U flags)
{
    if(self){
        destroyObject_08990464(self+16,2);
        if(flags&1)freeObject(self);
    }
}
}
static inline void drop(Byte* p)
{
    if(p)releaseBytes(p);
}
static inline void destroyRange(Byte* first,Byte* last,const Plain&){}
static inline void destroyRange(Pair* first,Pair* last,const Objects&)
{
    // The guest advances by one eight-byte record without a per-item call.
    for(Pair* p=first;p!=last;++p){}
}
static inline void destroyRange(Label* first,Label* last,const Objects&)
{
    for(Label* p=first;p!=last;++p){
        if(p && &p->count && p->data!=&emptyText)
            releaseImage(&mainHeap,reinterpret_cast<Byte*>(p->data));
    }
}
template<class T> static inline void dropArray(T* self)
{
    if(self && self->first)drop(reinterpret_cast<Byte*>(self->first));
}
static inline void dropRaw(RawData* self)
{
    if(self){
        destroyRange(self->first,self->end,Plain());
        dropArray(self);
    }
}
template<class T> static inline void dropItems(Array<T>* self)
{
    if(self){
        destroyRange(self->first,self->end,Objects());
        dropArray(self);
    }
}
extern "C" {
void destroyLabels(LabelOwner* self,U flags)
{
    if(self){
        self->methods=vtable_08ba947c;
        dropRaw(&self->extra);
        dropItems(&self->entries);
        dropItems(&self->labels);
        if(self){
            self->methods=vtable_08ba946c;
            service_08bb3468=0;
            if(self)self->methods=vtable_08ba8f9c;
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
