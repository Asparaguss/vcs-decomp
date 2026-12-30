struct Big {
    char pad0[276];
    int a;
    float b;
    char c;
    signed char flag;
};
extern "C" void f_88195bc(char* base, int idx, int b, int c, float x) {
    Big* e = (Big*)(base + idx * 28);
    e->a = c;
    e->c = b;
    e->flag &= ~1;
    e->b = x;
}
