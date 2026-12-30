extern "C" int sub_9950c(int, int, int*);
extern "C" int sub_99588(int, int, int, int);
extern "C" int sub_9a390(int, int, int, int);
extern "C" void sub_7a1c(int, int);

extern "C" void f_880ba60(int a0)
{
    int local;
    int s1 = sub_9950c(a0, 1, &local);
    int x = sub_99588(a0, 2, s1, 0);
    int y = sub_9a390(a0, s1, local, x);
    sub_7a1c(a0, y);
}
