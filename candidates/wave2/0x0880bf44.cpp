extern char sym_370360[];
extern "C" void sub_2654(int, int);
extern "C" void sub_39d0(int, int);
extern "C" int sub_2ae0(int, int);
extern "C" int sub_2888(int, int);
extern "C" void sub_3220(int);
extern "C" void sub_282c(int, int);
extern "C" void sub_3098(int, int);
extern "C" void sub_3414(int, int);
extern "C" void sub_3510(int, int);
extern "C" int sub_3294(int, int);
extern "C" void sub_3148(int, int);
extern "C" void sub_98ffc(int, int, void*);

extern "C" int f_880bf44(int a0)
{
    sub_2654(a0, 1);
    sub_39d0(a0, 0);
    if (sub_2ae0(a0, 1) == 0)
        return 1;
    if (sub_2888(a0, 1) == 1) {
        sub_3220(a0);
        sub_282c(a0, -1);
        sub_3098(a0, 1);
        sub_3414(a0, -10002);
    } else {
        int s1 = 0;
        if (sub_3294(a0, 1) != 0) {
            sub_3148(a0, -10002);
            s1 = sub_2ae0(a0, -1);
            sub_2654(a0, -2);
        }
        s1 ? (void)0 : sub_98ffc(a0, 1, sym_370360);
        sub_3294(a0, 1);
    }
    sub_3510(a0, 2);
    return 1;
}
