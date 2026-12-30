#include "layers.hpp"
namespace clean_teardown {
extern "C" {
void dispose_08a9b6a8(void*);
void finishBase_08aacb80(void*,U);
extern const U vtable_08ba49c8[];
extern const U vtable_08ba907c[];
void finishBase_08a7fb94(void*,U);
extern const U vtable_08ba4c50[];
extern const U vtable_08ba91f4[];
extern const U vtable_08ba50c0[];
extern const U vtable_08ba92f4[];
extern const U vtable_08ba6338[];
extern const U vtable_08ba969c[];
extern const U vtable_08ba6bb0[];
extern const U vtable_08ba984c[];
extern const U vtable_08ba7ba0[];
extern const U vtable_08ba9b1c[];
extern const U vtable_08ba86e0[];
extern const U vtable_08ba9bdc[];

void destroyLayer_08b66474(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba49c8;
        if(self){
            self->methods=vtable_08ba907c;
            dispose_08a9b6a8(self);
            finishBase_08aacb80(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b66754(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba4c50;
        if(self){
            self->methods=vtable_08ba91f4;
            dispose_08a9b6a8(self);
            finishBase_08a7fb94(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b66fb4(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba50c0;
        if(self){
            self->methods=vtable_08ba92f4;
            dispose_08a9b6a8(self);
            finishBase_08a7fb94(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b6d444(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6338;
        if(self){
            self->methods=vtable_08ba969c;
            dispose_08a9b6a8(self);
            finishBase_08aacb80(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b6d85c(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba6bb0;
        if(self){
            self->methods=vtable_08ba984c;
            dispose_08a9b6a8(self);
            finishBase_08aacb80(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b70654(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba7ba0;
        if(self){
            self->methods=vtable_08ba9b1c;
            dispose_08a9b6a8(self);
            finishBase_08a7fb94(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}

void destroyLayer_08b72d54(Member* self,U flags)
{
    if(self){
        self->methods=vtable_08ba86e0;
        if(self){
            self->methods=vtable_08ba9bdc;
            dispose_08a9b6a8(self);
            finishBase_08aacb80(self,0);
        }
        if(flags&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
