extern int g_880b2b0;
extern "C" void sub_994c0(int, int);
extern "C" int sub_3294(int, int);
extern "C" void sub_2da8(int);
extern "C" void sub_996dc(int, int, void*);
extern "C" int f_880b2b0(int a0)
{
    sub_994c0(a0, 1);
    if (sub_3294(a0, 1) == 0) {
        sub_2da8(a0);
        return 1;
    }
    sub_996dc(a0, 1, &g_880b2b0);
    return 1;
}
