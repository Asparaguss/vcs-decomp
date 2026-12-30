struct R { char pad0[2]; char b2; char pad1[33]; void* slot; };
struct Obj { char pad[988]; void* p988; };
extern "C" R* callee_09a930(void*);
extern "C" void callee_05d668(int, int);
extern "C" void callee_0157ba4(void*);
extern "C" void f_88a2bd4(Obj* self) {
    void* p = self->p988;
    if (p) {
        R* r = callee_09a930(p);
        if (r) {
            r->b2 = 0;
            callee_05d668(11, 0);
            r = callee_09a930(self->p988);
            void* slot = r->slot;
            if (slot && slot != (void*)0xAAAAAAAA) {
                ((void(*)(void*))slot)(r);
            } else {
                callee_0157ba4(r);
            }
            callee_05d668(11, 1);
        }
    }
}
