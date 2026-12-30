struct Inner { char pad[52]; unsigned short c; };
struct Outer { char pad[100]; Inner* p; };
extern char g_1f250;
extern void* g_1d698;
extern "C" void* sub_2d8560(char*, unsigned short);
extern "C" void sub_5e890(void*, void*, int);
extern "C" int f_88fcfd8(char* a0) {
    g_1d698 = sub_2d8560(&g_1f250, ((Outer*)&g_1f250)->p->c);
    sub_5e890(a0, a0 + 16, 1);
    return 0;
}
