extern char sym1_880b31c[4096];
extern char sym2_880b31c[4096];
extern int g_880b31c;
extern "C" int sub_2888(int, int);
extern "C" void sub_9946c(int, int, int);
extern "C" void sub_98ffc(int, int, void*);
extern "C" int sub_996dc(int, int, void*);
extern "C" void sub_991fc(int, void*);
extern "C" void sub_2654(int, int);
extern "C" void sub_3510(int, int);

extern "C" int f_880b31c(int a0)
{
    int s3 = sub_2888(a0, 2);
    sub_9946c(a0, 1, 5);
    (s3 != 0 && s3 != 5) ? sub_98ffc(a0, 2, sym1_880b31c) : (void)0;
    if (sub_996dc(a0, 1, &g_880b31c)) {
        sub_991fc(a0, sym2_880b31c);
    }
    sub_2654(a0, 2);
    sub_3510(a0, 1);
    return 1;
}
