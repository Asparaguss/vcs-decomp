extern "C" {
struct S95d8 {
    unsigned char p0[48];
    unsigned idx;
    unsigned char p1[26268];
    unsigned arr[4];
};
extern unsigned char* g95d8_base;
void func_088c95d8(S95d8* s, unsigned* a1, unsigned* a2,
                   unsigned a3, unsigned t0)
{
    unsigned v;
    if (t0 == 0) {
        v = (unsigned)g95d8_base + 6028;
        *a1 = v;
    } else {
        unsigned t1 = s->idx & 3;
        v = s->arr[t1];
        v = v % t0;
        v = a3 + v;
        *a1 = v;
        if (v == *a2) {
            v++;
            *a1 = v;
            if (v >= a3 + t0) {
                *a1 = a3;
                v = a3;
            }
        }
    }
    *a2 = v;
}
}
