struct S_8832f40 { unsigned char pad0[1032]; float f; };
extern "C" int sub_309940(void*, int);
extern "C" void sub_309904(void*, int, int);
extern "C" void f_8832f40(S_8832f40* self) {
    void* p = (void*)((char*)self + 944);
    int v = sub_309940(p, 1);
    if (v >= 0 && v < 2) {
        sub_309904(p, 1, 2);
    }
    self->f = -2.0f;
}
