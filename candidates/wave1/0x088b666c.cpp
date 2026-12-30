struct S {
    unsigned char pad0[12];
    int* a;
    unsigned char pad1[20];
    int* b;
    unsigned char pad2[8];
    int i;
};
extern "C" int* f_088b666c(S* s) { int n = s->b[s->i] * 3; return s->a + n; }
