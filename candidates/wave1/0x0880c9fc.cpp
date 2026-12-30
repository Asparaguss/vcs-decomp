extern int g_880c9fca, g_880c9fcb;
extern "C" void sub_88f8();
extern "C" void sub_9980c(int, void*, void*, int);
extern "C" void sub_3220(int);
extern "C" void sub_2e68(int, void*);
extern "C" void sub_273c(int, int);
extern "C" void sub_33cc(int, int);
extern "C" void sym_880c9fc();

extern "C" int f_880c9fc(int a0)
{
    sub_88f8();
    sub_9980c(a0, &g_880c9fca, (void*)sym_880c9fc, 0);
    sub_3220(a0);
    sub_2e68(a0, &g_880c9fcb);
    sub_273c(a0, -2);
    sub_33cc(a0, -10001);
    return 0;
}
