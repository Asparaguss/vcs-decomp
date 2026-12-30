typedef unsigned U;
struct X { U data; const U* methods; };
extern "C" void clearChildren_0889e5dc(X*);
extern "C" void deleteObject_08abe2c0(void*);
extern "C" const U vtable_08ba95a0[];
extern "C" const U vtable_08ba545c[];
extern "C" const U vtable_08ba4f9c[];
extern void* service_08bb346c;
extern "C" void destroy_0889e744(X* self, U flags)
{
    if (self) {
        self->methods = vtable_08ba95a0;
        clearChildren_0889e5dc(self);
        if (self) {
            self->methods = vtable_08ba545c;
            service_08bb346c = 0;
            if (self) self->methods = vtable_08ba4f9c;
        }
        if (flags & 1) deleteObject_08abe2c0(self);
    }
}
