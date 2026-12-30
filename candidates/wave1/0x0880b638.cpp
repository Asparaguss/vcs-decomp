extern "C" void sub_994c0(int, int);
extern "C" int sub_29b4(int, int, int);
extern "C" void sub_3098(int, int);

extern "C" int f_880b638(int a0)
{
    sub_994c0(a0, 1);
    sub_994c0(a0, 2);
    int v = sub_29b4(a0, 1, 2);
    sub_3098(a0, v);
    return 1;
}
