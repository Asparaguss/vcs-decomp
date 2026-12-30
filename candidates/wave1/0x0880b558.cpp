extern char sym1_880b558[4096];
extern char sym2_880b558[4096];
extern "C" void sub_9946c(int, int, int);
extern "C" void sub_73dc(int);
extern "C" int sub_74c0(int);
extern "C" void sub_991fc(int, void*);
extern "C" void sub_2654(int, int);
extern "C" void sub_282c(int, int);
extern "C" int sub_292c(int, int);
extern "C" float sub_2a88(int, int);
extern "C" void sub_27c4(int, int);
extern "C" int sub_35c4(int, int);

extern "C" int f_880b558(int a0)
{
    sub_9946c(a0, 2, 5);
    sub_73dc(a0);
    if (sub_74c0(a0) != 0)
        sub_991fc(a0, sym1_880b558);
    else
        sub_2654(a0, -3);
    sub_282c(a0, 2);
    if (sub_292c(a0, 1) != 0 && sub_2a88(a0, 1) == 0.0f) {
        sub_27c4(a0, -10001);
    } else if (sub_35c4(a0, -2) == 0) {
        sub_991fc(a0, sym2_880b558);
    }
    return 0;
}
