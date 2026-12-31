extern char g_1f250;
extern void* g_1d698;
extern "C" void* sub_2d8734(void*);
extern "C" void sub_5e890(void*, void*, int);
extern "C" int f_88fce1c(char* a0) {
    g_1d698 = sub_2d8734(&g_1f250);
    sub_5e890(a0, a0 + 16, 1);
    return 0;
}
