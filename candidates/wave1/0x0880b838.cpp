extern "C" void sub_9946c(int, int, int);
extern "C" void sub_2654(int, int);
extern "C" int sub_38b0(int, int);
extern "C" void sub_2da8(int);

extern "C" int f_880b838(int a0)
{
    sub_9946c(a0, 1, 5);
    sub_2654(a0, 2);
    if (sub_38b0(a0, 1))
        return 2;
    sub_2da8(a0);
    return 1;
}
