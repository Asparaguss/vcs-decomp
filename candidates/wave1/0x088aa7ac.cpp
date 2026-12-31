struct E { char pad[45]; unsigned char flag; char pad2[2]; };
extern E t_88aa7ac[16];
extern "C" void callee_88aa7ac(E*);
extern "C" void f_88aa7ac() {
    for (int i = 0; i < 16; ++i)
        if (t_88aa7ac[i].flag) callee_88aa7ac(&t_88aa7ac[i]);
}
