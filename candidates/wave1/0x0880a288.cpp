extern "C" int callee_1827f8(int, int);
extern "C" int wrap_880a288(int x, int v)
{
    return callee_1827f8(v & 0xff, 0xff);
}
