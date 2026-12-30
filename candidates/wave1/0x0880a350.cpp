extern "C" int callee_182890(int, int);
extern int g_880a350;
extern "C" int wrap_880a350(int unused, int v, int x)
{
    if ((v & 0xff) < 8) {
        g_880a350 = 0x12c;
        return (signed char)callee_182890(x, v & 0xff);
    }
    return 0;
}
