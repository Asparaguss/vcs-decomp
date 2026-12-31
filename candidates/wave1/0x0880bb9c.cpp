extern char sym_880bb9c[4096];
extern int g_880bb9c;
extern "C" void sub_994c0(int, int);
extern "C" int sub_2ae0(int, int);
extern "C" int sub_99588(int, int, void*, int);
extern "C" int sub_991fc(int, void*, int);
extern "C" void sub_2654(int, int);

extern "C" int f_880bb9c(int a0)
{
    int res = 1;
    sub_994c0(a0, 1);
    if (sub_2ae0(a0, 1) == 0) {
        res = (int)&g_880bb9c;
        int v = sub_99588(a0, 2, sym_880bb9c, 0);
        res = sub_991fc(a0, (void*)res, v);
        return res;
    }
    sub_2654(a0, 1);
    return res;
}
