#include "../membership/members.hpp"
#include "../vectors/store.hpp"

namespace clean_membership {
using clean_vectors::Kind;
using clean_heap::releaseBytes;
extern "C" {
void freeObject(Byte*);
extern const U vtable_08ba6e88[];
extern const U vtable_08ba6ed0[];
extern const U vtable_08ba6f18[];
extern const U vtable_08ba6f60[];
extern const U vtable_08ba6fa8[];
extern const U vtable_08ba6ff0[];
}

// The lists own their storage. Member pointers are borrowed and trivially destructible.
static inline void destroyMembers(Member**,Member**,const Kind&) {}
static inline void finish(Member** begin,Member** end)
{
    const Kind& tag=Kind();
    destroyMembers(begin,end,tag);
}
static inline void releaseStorage(Member** first)
{
    if(first)releaseBytes(reinterpret_cast<Byte*>(first));
}
static inline void clearStorage(Members* list)
{
    if(list && list->first)releaseStorage(list->first);
}
static inline void dispose(Members* list)
{
    if(list){
        finish(list->first,list->last);
        clearStorage(list);
    }
}

extern "C" void releasePair_08a022ac(Group* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6ed0;
        if(self){
            self->methods=vtable_08ba6e88;
            dispose(&self->active);
            dispose(&self->waiting);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

extern "C" void releasePair_08a023fc(Group* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6f18;
        if(self){
            self->methods=vtable_08ba6e88;
            dispose(&self->active);
            dispose(&self->waiting);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

extern "C" void releasePair_08a024d4(Group* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6f60;
        if(self){
            self->methods=vtable_08ba6e88;
            dispose(&self->active);
            dispose(&self->waiting);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

extern "C" void releasePair_08a025ac(Group* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6fa8;
        if(self){
            self->methods=vtable_08ba6e88;
            dispose(&self->active);
            dispose(&self->waiting);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

extern "C" void releasePair_08a026ac(Group* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6ff0;
        if(self){
            self->methods=vtable_08ba6e88;
            dispose(&self->active);
            dispose(&self->waiting);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

extern "C" void releasePair_08a01904(Group* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6e88;
        dispose(&self->active);
        dispose(&self->waiting);
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
