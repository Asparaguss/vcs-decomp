extern "C" {
struct E9ed4 { float a, b, c, pad; };
struct S9ed4 {
    unsigned char f0;
    unsigned char pad[26159];
    E9ed4 e[5];
    unsigned char flag[8];
};
void func_088c9ed4(S9ed4* s, unsigned char i, float a, float b, float c)
{
    if (s->f0 && i < 5) {
        s->flag[i] = 0;
        s->e[i].a = a;
        s->e[i].b = b;
        s->e[i].c = c;
    }
}
}
