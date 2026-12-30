struct S {
    int a;
    int b;
    int c;
    int d;
    char pad[9];
    signed char flags;
};
extern "C" S* f_8818820(S* s) {
    s->a = 0;
    s->b = 0;
    s->c = -2;
    s->d = 0;
    s->flags &= ~1;
    return s;
}
