typedef int Quad __attribute__((mode(V4SF)));
extern "C" void f_88f83cc(char* a0, void* a1) {
    *(Quad*)a1 = *(Quad*)(a0 + 16);
}
