extern "C" void sub_994c0(int, int);
extern "C" int sub_2888(int, int);
extern "C" int sub_28b4(int, int);
extern "C" int sub_2e68(int, int);

extern "C" int f_880b7dc(int a0)
{
    sub_994c0(a0, 1);
    int v = sub_2888(a0, 1);
    v = sub_28b4(a0, v);
    sub_2e68(a0, v);
    return 1;
}
