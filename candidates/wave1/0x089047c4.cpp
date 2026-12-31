typedef unsigned short H; typedef unsigned char B;
extern "C" void* memset(void*, int, unsigned);
struct P { void* p0; void* p1; void* p2; void* p3; char h[8]; };
extern "C" P* leaf_089047c4(P* a)
{
    H v = 0xffff;
    H* p = (H*)a->p0; p += 0x10; p[-0x10] = v;
    p = (H*)a->p1; p += 0xa; p[-0xa] = v;
    p = (H*)a->p2; p += 0x30; p[-0x30] = v;
    p = (H*)a->p3; p += 0x40; p[-0x40] = v;
    memset((char*)a + 0x10, 0, 8);
    return a;
}
