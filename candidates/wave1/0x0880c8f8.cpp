extern char sym1_880c8f8[4096];
extern char sym2_880c8f8[4096];
extern char g1_880c8f8, g2_880c8f8, g3_880c8f8, g4_880c8f8, g5_880c8f8, g6_880c8f8;
extern "C" void sub_2de0(int, void*, int);
extern "C" void sub_282c(int, int);
extern "C" void sub_9980c(int, int, void*, int);
extern "C" void sub_3414(int, int);
extern "C" void sub_3220(int);
extern "C" void sub_3510(int, int);
extern "C" void sub_2fa8(int, void*, int);

extern "C" void f_880c8f8(int a0)
{
    sub_2de0(a0, &g1_880c8f8, 2);
    sub_282c(a0, -10001);
    sub_9980c(a0, 0, sym1_880c8f8, 0);
    sub_2de0(a0, &g2_880c8f8, 8);
    sub_2de0(a0, &g3_880c8f8, 9);
    sub_3414(a0, -3);
    sub_2de0(a0, &g4_880c8f8, 8);
    sub_3220(a0);
    sub_282c(a0, -1);
    sub_3510(a0, -2);
    sub_2de0(a0, &g5_880c8f8, 6);
    sub_2de0(a0, &g6_880c8f8, 1);
    sub_3414(a0, -3);
    sub_2fa8(a0, sym2_880c8f8, 1);
    sub_3414(a0, -3);
    sub_3414(a0, -1);
}
