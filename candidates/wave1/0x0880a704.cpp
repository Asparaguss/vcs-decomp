extern int g_880a704a;
extern int g_880a704b;
extern char sym_880a704[4096];
extern "C" void sub_29794(void*);
extern "C" void sub_35c680(void*);
extern "C" int sub_2a9b4(void*);

extern "C" int f_880a704(unsigned char* a0)
{
    if (g_880a704a == 0) {
        g_880a704a = 1;
        sub_29794(sym_880a704);
        sub_35c680(&g_880a704b);
    }
    if (sub_2a9b4(sym_880a704))
        return 0x7f;
    if (a0[8] < 127)
        return a0[8];
    return a0[7];
}
