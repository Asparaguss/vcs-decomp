typedef unsigned char B;
typedef int Quad __attribute__((mode(V4SF)));

// Copy a 34-byte record: two 16-byte blocks followed by two bytes.
extern "C" B* copyRecord(B* p0, B* p1)
{
    Quad q0 = *(const Quad*)(p1 + 0);
    *(volatile Quad*)(p0 + 0) = q0;
    Quad q1 = *(const Quad*)(p1 + 16);
    *(volatile Quad*)(p0 + 16) = q1;
    B* d = p0 + 32;
    const B* s = p1 + 32;
    B b0 = s[0];
    B b1 = s[1];
    d[0] = b0;
    d[1] = b1;
    return p0;
}
