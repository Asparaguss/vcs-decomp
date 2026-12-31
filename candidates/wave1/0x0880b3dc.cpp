extern char symA_880b3dc[4096];
extern char symB_880b3dc[4096];
extern char gA_880b3dc;
extern char gB_880b3dc;
extern "C" int sub_2888(int, int);
extern "C" void sub_282c(int, int);
extern "C" float sub_99684(int, float, int);
extern "C" void sub_98ffc(int, int, void*);
extern "C" int sub_1e29e8(int, int, void*);
extern "C" void sub_1e2f54(int, void*, void*);
extern "C" void sub_991fc(int, void*, int);

extern "C" void f_880b3dc(int a0)
{
    char buf[96];
    if (sub_2888(a0, 1) == 6) {
        sub_282c(a0, 1);
    } else {
        int s1 = (int)sub_99684(a0, 1.0f, 1);
        s1 < 0 ? sub_98ffc(a0, 1, symA_880b3dc) : (void)0;
        if (sub_1e29e8(a0, s1, buf) == 0)
            sub_98ffc(a0, 1, &gA_880b3dc);
        sub_1e2f54(a0, &gB_880b3dc, buf);
        if (sub_2888(a0, -1) == 0)
            sub_991fc(a0, symB_880b3dc, s1);
    }
}
