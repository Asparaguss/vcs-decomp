extern int g_880b4c0;
extern "C" void sub_3344(int, int);
extern "C" void sub_2de0(int, void*, int);
extern "C" void sub_3148(int, int);
extern "C" int sub_2888(int, int);

extern "C" int f_880b4c0(int a0)
{
    sub_3344(a0, -1);
    sub_2de0(a0, &g_880b4c0, 6);
    sub_3148(a0, -2);
    return sub_2888(a0, -1) != 0;
}
