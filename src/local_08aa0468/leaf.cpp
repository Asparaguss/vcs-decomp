typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" U leaf_08aa0468(B* p0, B* p1, B* p2)
{
    U value0 = ((U)p0 + 16);
    Quad quad1 = *(const Quad*)((U)p1 + 0);
    *(volatile Quad*)((U)p0 + 0) = quad1;
    Quad quad3 = *(const Quad*)((U)p2 + 0);
    *(volatile Quad*)(value0 + 0) = quad3;
    return (U)p0;
}
