extern "C" float sub_99684(int, float, int);
extern "C" void sub_994c0(int, int);
extern "C" int sub_2984(int, int);
extern "C" void sub_282c(int, int);
extern "C" void sub_99184(int, int);
extern "C" void sub_3904(int, int);
extern "C" void sub_3890(int);

extern "C" void f_880b208(int a0)
{
    int s1 = (int)sub_99684(a0, 1.0f, 2);
    sub_994c0(a0, 1);
    if (sub_2984(a0, 1) == 0 || s1 == 0) {
        sub_282c(a0, 1);
    } else {
        sub_99184(a0, s1);
        sub_282c(a0, 1);
        sub_3904(a0, 2);
    }
    sub_3890(a0);
}
