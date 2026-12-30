extern int g_arr[5];
extern void* svc_3434;
extern "C" void fn_6189c(void*, void*, int, int*);
extern "C" void fn_36172c(void);
extern "C" void* fn_1e8170(void*, int);
extern "C" void fn_1e8260(void*);
extern "C" void fn_5e890(void*, void*, int);
extern "C" int f_887e418(void* self) {
    fn_6189c(self, (char*)self+16, 2, g_arr);
    if(!svc_3434) fn_36172c();
    void* p = fn_1e8170(svc_3434, g_arr[0]);
    unsigned char r = (g_arr[1] != 0);
    *(unsigned char*)((char*)p+25) = r & 0xff;
    if(!svc_3434) fn_36172c();
    fn_1e8260(svc_3434);
    return 0;
}
