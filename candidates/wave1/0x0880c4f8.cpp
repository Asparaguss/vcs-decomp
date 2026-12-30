extern char sym1_880c4f8[4096];
extern char sym2_880c4f8[4096];
extern "C" int sub_24c0(int, int);
extern "C" void sub_991fc(int, void*);
extern "C" void sub_2564(int, int, int);
extern "C" int sub_6e734(int, int);
extern "C" int sub_2634(int);

extern "C" int f_880c4f8(int a0, int a1, int a2)
{
    if (sub_24c0(a1, a2) == 0)
        sub_991fc(a0, sym1_880c4f8);
    sub_2564(a0, a1, a2);
    if (sub_6e734(a1, a2) == 0) {
        int s2 = sub_2634(a1);
        if (sub_24c0(a0, s2) == 0)
            sub_991fc(a0, sym2_880c4f8);
        sub_2564(a1, a0, s2);
        return s2;
    }
    sub_2564(a1, a0, 1);
    return -1;
}
