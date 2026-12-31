extern char sym_880c5d4[4096];
extern "C" int sub_2cc8(int, int);
extern "C" void sub_98ffc(int, int, void*);
extern "C" int sub_2634(int);
extern "C" int sub_84f8(int, int, int);
extern "C" void sub_3098(int, int);
extern "C" void sub_273c(int, int);

extern "C" int f_880c5d4(int a0)
{
    int s1 = sub_2cc8(a0, 1);
    s1 == 0 ? sub_98ffc(a0, 1, sym_880c5d4) : (void)0;
    int v = sub_2634(a0);
    s1 = sub_84f8(a0, s1, v - 1);
    if (s1 < 0) {
        sub_3098(a0, 0);
        sub_273c(a0, -2);
        return 2;
    }
    sub_3098(a0, 1);
    s1++;
    sub_273c(a0, -s1);
    return s1;
}
