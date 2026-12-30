extern "C" int sub_99588(int, int, int, int);
extern "C" int sub_2634(int);
extern "C" int sub_9a124(int, int);
extern "C" void sub_3890(int);
extern "C" void sub_3644(int, int, int);

extern "C" int f_880bb14(int a0)
{
    int s2 = sub_99588(a0, 1, 0, 0);
    int s1 = sub_2634(a0);
    if (sub_9a124(a0, s2))
        sub_3890(a0);
    sub_3644(a0, 0, -1);
    return sub_2634(a0) - s1;
}
