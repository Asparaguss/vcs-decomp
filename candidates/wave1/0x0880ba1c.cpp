extern "C" void sub_2da8(int);
extern "C" void sub_273c(int, int);

extern "C" int f_880ba1c(int a0, int a1)
{
    if (a1 == 0)
        return 1;
    sub_2da8(a0);
    sub_273c(a0, -2);
    return 2;
}
