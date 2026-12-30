typedef unsigned char B;
typedef int Quad __attribute__((mode(V4SF)));

// Copy two 16-byte blocks from two sources into a destination pair.
extern "C" void copyQuads(B* p0, B* p1, B* p2)
{
    *(volatile Quad*)(p0 + 0) = *(const Quad*)(p1 + 0);
    *(volatile Quad*)(p0 + 16) = *(const Quad*)(p2 + 0);
    asm volatile("" ::: "memory");
}
