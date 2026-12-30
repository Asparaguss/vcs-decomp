extern "C" {
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x, y, z, w; };
union VQ { V4 v; Quad q; };
struct E { int handle; char pad0[12]; VQ vec; int b; float c; int d; unsigned char f44; };
void remove_88622f4(E* e, int h) {
    unsigned short i = 0;
    const int neg = -1;
        while (i < 16) {
        if (e[i].handle == h) {
e[i].handle = neg;
            volatile Quad* d = (volatile Quad*)&e[i].vec;
            VQ v;
            v.v.x = -5000.0f; v.v.y = -5000.0f; v.v.z = -5000.0f;
            const Quad* s = (const Quad*)&v;
            *d = *s;
            e[i].b = neg; e[i].c = 0.0f; e[i].d = 0; e[i].f44 = 0;
        }
        i++;
    }
}
}
