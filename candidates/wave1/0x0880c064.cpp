extern int g1_880c064, g2_880c064;
extern "C" void sub_2e68(int, void*);
extern "C" void sub_30dc(int, int);
extern "C" int sub_2b2c(int, int);
extern "C" void sub_2654(int, int);

extern "C" void* f_880c064(int a0)
{
    sub_2e68(a0, &g1_880c064);
    sub_30dc(a0, -10001);
    void* v = (void*)sub_2b2c(a0, -1);
    sub_2654(a0, -2);
    if (v != 0) return v;
    return &g2_880c064;
}
