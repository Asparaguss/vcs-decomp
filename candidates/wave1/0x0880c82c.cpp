extern char sym_880c82c[4096];
extern char g1_880c82c;
extern char g2_880c82c;
extern char g3_880c82c;
extern "C" int sub_2cc8(int, int);
extern "C" void sub_98ffc(int, int, void*);
extern "C" void sub_2de0(int, void*, int);
extern "C" int sub_1e29e8(int, int, void*);
extern "C" int sub_2634(int);

extern "C" int f_880c82c(int a0)
{
    char buf[96];
    int res = 1;
    int s1 = sub_2cc8(a0, 1);
    s1 == 0 ? sub_98ffc(a0, 1, sym_880c82c) : (void)0;
    if (a0 == s1) {
        sub_2de0(a0, &g1_880c82c, 7);
    } else if (sub_1e29e8(s1, 0, buf) == 0 && sub_2634(s1) == 0) {
        sub_2de0(a0, &g2_880c82c, 4);
    } else {
        sub_2de0(a0, &g3_880c82c, 9);
    }
    return res;
}
