extern "C" int sub_2cc8(int, int);
extern "C" int sub_2634(int);
extern "C" int sub_84f8(int, int, int);
extern "C" int sub_2984(int, int);
extern "C" void sub_99184(int, int);
extern "C" void sub_273c(int, int);
extern "C" void sub_3904(int, int);
extern "C" void sub_3890(int);

extern "C" int f_880c684(int a0)
{
    int s1 = sub_2cc8(a0, -10002);
    int v = sub_2634(a0);
    s1 = sub_84f8(a0, s1, v);
    if (s1 < 0) {
        if (sub_2984(a0, -1)) {
            sub_99184(a0, 1);
            sub_273c(a0, -2);
            sub_3904(a0, 2);
        }
        sub_3890(a0);
    }
    return s1;
}
