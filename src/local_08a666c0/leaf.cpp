typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" void leaf_08a666c0(U p0, B* p1)
{
    Quad quad0 = *(const Quad*)((U)p1 + 0);
    U value1 = ((U)p0 + 320);
    *(Quad*)(value1 + 0) = quad0;
}
