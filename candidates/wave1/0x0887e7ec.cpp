extern int g_arr[5];
extern void* svc_3434;
extern "C" void fn_6189c(void*, void*, int, int*);
extern "C" void fn_36172c(void);
extern "C" void* fn_1e8170(void*, int);
extern "C" void fn_1e8260(void*);
extern "C" void fn_5e890(void*, void*, int);
extern "C" int f_887e7ec(void* self) {
    fn_6189c(self, (char*)self+16, 1, g_arr);
    if(!svc_3434) fn_36172c();
    void* p = fn_1e8170(svc_3434, g_arr[0]);
    g_arr[0] = *(unsigned char*)((char*)p+25);
    fn_5e890(self, (char*)self+16, 1);
    return 0;
}
