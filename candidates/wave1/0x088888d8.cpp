extern "C" int test_2a7b88();
typedef unsigned char B;
extern "C" int f(B* p0, int v)
{
    int vv = v & 0xff;
    if (test_2a7b88() && p0[1398] == vv)
        return 1;
    return 0;
}
