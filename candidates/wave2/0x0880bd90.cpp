extern char s_880bd90_1, s_880bd90_2, s_880bd90_3, s_880bd90_4;
extern char s_880bd90_5, s_880bd90_6, s_880bd90_7, s_880bd90_8, s_880bd90_9;
extern "C" void sub_994c0(int, int);
extern "C" int sub_9976c(int, int, void*);
extern "C" int sub_2888(int, int);
extern "C" void sub_2de0(int, void*, int);
extern "C" int sub_2ae0(int, int);
extern "C" void sub_2e68(int, void*);
extern "C" int sub_2b2c(int, int);
extern "C" void sub_282c(int, int);
extern "C" int sub_2c5c(int, int);
extern "C" int sub_2d08(int, int);
extern "C" int sub_2cc8(int, int);
extern "C" void sub_3522d8(void*, void*, int);

extern "C" int f_880bd90(int a0)
{
    char buf[128];
    int ret = 1;
    sub_994c0(a0, 1);
    if (sub_9976c(a0, 1, &s_880bd90_1) != 0)
        return ret;
    switch (sub_2888(a0, 1)) {
    case 3:
        sub_2e68(a0, (void*)sub_2b2c(a0, 1));
        return ret;
    case 4:
        sub_282c(a0, 1);
        return ret;
    case 1:
        sub_2e68(a0, sub_2ae0(a0, 1) ? &s_880bd90_2 : &s_880bd90_3);
        return ret;
    case 5:
        sub_3522d8(buf, &s_880bd90_5, sub_2d08(a0, 1));
        break;
    case 6:
        sub_3522d8(buf, &s_880bd90_6, sub_2d08(a0, 1));
        break;
    case 2:
    case 7:
        sub_3522d8(buf, &s_880bd90_4, sub_2c5c(a0, 1));
        break;
    case 8:
        sub_3522d8(buf, &s_880bd90_7, sub_2cc8(a0, 1));
        break;
    case 0:
        sub_2de0(a0, &s_880bd90_9, 3);
        return ret;
    }
    sub_2e68(a0, buf);
    return ret;
}
