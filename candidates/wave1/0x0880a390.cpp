extern "C" int callee_183958(int, int);
extern "C" int wrap_880a390(int unused, int v, int x)
{
    if ((v & 0xff) < 8) {
        return callee_183958(x, v & 0xff);
    }
    return 0;
}
