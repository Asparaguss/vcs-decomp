typedef unsigned char B;
extern "C" void f(B* p0, unsigned char v, int a2)
{
    if (p0[0] && v < 113) {
        p0[1388] = 1;
        p0[1389] = v;
        int sentinel = -1;
        if (a2 != sentinel) {
            unsigned* rec = (unsigned*)(p0 + 12 * v);
            rec[7] = a2;
            ((unsigned*)p0)[348] = a2 % rec[6];
        } else {
            ((unsigned*)p0)[348] = sentinel;
        }
    }
}
