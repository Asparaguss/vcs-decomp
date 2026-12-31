extern char g_880b910;
extern "C" float sub_2a88(int, int);
extern "C" void sub_9946c(int, int, int);
extern "C" int sub_2888(int, int);
extern "C" void sub_2de0(int, void*, int);
extern "C" void sub_3148(int, int);
extern "C" void sub_282c(int, int);
extern "C" void sub_2dc0(int, float);
extern "C" void sub_31ac(int, int, int);

extern "C" int f_880b910(int a0)
{
    float s = sub_2a88(a0, 2);
    sub_9946c(a0, 1, 5);
    if (s == 0.0f) {
        if (sub_2888(a0, 2) == -1) {
            sub_2de0(a0, &g_880b910, 6);
            sub_3148(a0, -10001);
            sub_282c(a0, 1);
            sub_2dc0(a0, 0.0f);
            return 3;
        }
    }
    float t = s + 1.0f;
    sub_2dc0(a0, t);
    sub_31ac(a0, 1, (int)t);
    return sub_2888(a0, -1) == 0 ? 0 : 2;
}
