typedef unsigned U;
struct Child { U data[24]; };
struct Base { U unk0; const U* methods; Child* child[1]; };
extern "C" void* reserveObject_08abe278(U);
extern "C" void initializeBase_08a1a2dc(Child*, int);
extern "C" const U vtable_08ba945c[];
extern "C" Base* initializeBase_0889e664(Base* self)
{
    self->methods = vtable_08ba945c;
    for (int i = 0; i < 1; i++) {
        Child* p = 0;
        Child* mem = static_cast<Child*>(reserveObject_08abe278(sizeof(Child)));
        if (mem) {
            initializeBase_08a1a2dc(mem, i);
            p = mem;
        }
        self->child[i] = p;
    }
    return self;
}
