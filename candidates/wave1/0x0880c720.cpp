extern char sym_880c720[4096];
extern "C" int sub_25d0(int);
extern "C" int sub_2888(int, int);
extern "C" int sub_28e0(int, int);
extern "C" void sub_98ffc(int, int, void*);
extern "C" void sub_282c(int, int);
extern "C" void sub_2564(int, int, int);

extern "C" int f_880c720(int a0)
{
    int s2 = sub_25d0(a0);
    sub_2888(a0, 1) != 6 || sub_28e0(a0, 1) != 0 ? sub_98ffc(a0, 1, sym_880c720) : (void)0;
    sub_282c(a0, 1);
    sub_2564(a0, s2, 1);
    return 1;
}
