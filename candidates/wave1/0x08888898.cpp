typedef unsigned char B;
struct S { char pad[1416]; float arr[9]; };
extern "C" void f(S* s, unsigned i, unsigned v)
{
    if (i < 9)
        s->arr[i] += (float)v;
}
