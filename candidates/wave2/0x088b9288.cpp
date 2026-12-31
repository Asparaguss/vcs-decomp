extern "C" char vtable_08ba5758[];
extern "C" void ctor_08b86c4();
extern "C" void vecCtor_08b60e20(void*, int, int, void(*)(), int, int);
extern "C" void finishBase_08ac5ae8(void*, int);
extern "C" void freeObject_08abe2c0(void*);

struct Obj {
    char pad0[0x24];
    void* vtable;
    char pad1[0xb8 - 0x28];
    void* ptrs[9];
    char elems[9 * 12];
};

extern "C" void destroy_088b9288(Obj* obj, int flags)
{
    if (obj) {
        obj->vtable = vtable_08ba5758;
        for (int i = 0; i < 9; ++i) {
            if (obj->ptrs[i]) obj->ptrs[i] = 0;
        }
        vecCtor_08b60e20(obj->elems, 9, 12, ctor_08b86c4, 0, 0);
        finishBase_08ac5ae8(obj, 0);
        if (flags & 1) freeObject_08abe2c0(obj);
    }
}
