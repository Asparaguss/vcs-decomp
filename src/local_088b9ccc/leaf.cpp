typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" void leaf_088b9ccc(B* p0, B* p1, B* p2, U p3, U p4)
{
    Quad quad0 = *(const Quad*)((U)p1 + 0);
    *(volatile Quad*)((U)p0 + 0) = quad0;
    Quad quad2 = *(const Quad*)((U)p2 + 0);
    U value3 = ((U)p0 + 16);
    *(volatile Quad*)(value3 + 0) = quad2;
    p0[32] = (U)p3;
    p0[33] = (U)p4;
}
