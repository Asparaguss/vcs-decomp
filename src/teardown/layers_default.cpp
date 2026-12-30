#include "layers.hpp"
namespace clean_teardown {
extern "C" {
void dispose_08a9b6a8(void*);
void finishBase_089e815c(void*,U);
extern const U vtable_08ba5c58[];
extern const U vtable_08ba958c[];
extern const U vtable_08ba87a0[];
extern const U vtable_08ba9cac[];

void destroyLayer_08965740(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba5c58;
        if(self){
            self->methods=vtable_08ba958c;
            dispose_08a9b6a8(self);
            finishBase_089e815c(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b1e994(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba87a0;
        if(self){
            self->methods=vtable_08ba9cac;
            dispose_08a9b6a8(self);
            finishBase_089e815c(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
