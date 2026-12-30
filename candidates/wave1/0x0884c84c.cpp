typedef unsigned U;
struct Obj { U field0; const void* methods; };
extern "C" {
extern const U vtable_a[], vtable_b[], vtable_c[];
extern U service_x;
void memberDestroy(void*,U);
void dispose_x(void*);
void f(Obj* self, U flags){
    if(self){
        self->methods = vtable_a;
        memberDestroy(reinterpret_cast<char*>(self)+36, 2);
        if(self){
            self->methods = vtable_b;
            service_x = 0;
            if(self) self->methods = vtable_c;
        }
        if(flags & 1) dispose_x(self);
    }
}
}
