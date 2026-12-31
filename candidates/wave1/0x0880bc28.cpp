extern char sym_880bc28[4096];
extern "C" void sub_9946c(int, int, int);
extern "C" int sub_99b90(int, int);
extern "C" void sub_99420(int, int, void*);
extern "C" void sub_31ac(int, int, int);

extern "C" int f_880bc28(int a0)
{
    sub_9946c(a0, 1, 5);
    int n = sub_99b90(a0, 1);
    sub_99420(a0, n, sym_880bc28);
    int i = 1;
    while (i <= n) { sub_31ac(a0, 1, i); i++; }
    return n;
}
