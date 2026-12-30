typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" void leaf_0894965c(U p0, B* p1, U p2, float scalar0)
{
    signed char dir = (signed char)p2;
    *(volatile Quad *)p1 = *(const volatile Quad *)(p0 + 0x30);
    switch (dir) {
    case 0:
        ((float *)p1)[1] += scalar0;
        break;
    case 1:
        ((float *)p1)[0] += scalar0 * 0.8660254f;
        ((float *)p1)[1] += scalar0 * 0.5f;
        break;
    case 2:
        ((float *)p1)[0] += scalar0 * 0.8660254f;
        ((float *)p1)[1] -= scalar0 * 0.5f;
        break;
    case 3:
        ((float *)p1)[1] -= scalar0;
        break;
    case 4:
        ((float *)p1)[0] -= scalar0 * 0.8660254f;
        ((float *)p1)[1] -= scalar0 * 0.5f;
        break;
    case 5:
        ((float *)p1)[0] -= scalar0 * 0.8660254f;
        ((float *)p1)[1] += scalar0 * 0.5f;
        break;
    }
}
