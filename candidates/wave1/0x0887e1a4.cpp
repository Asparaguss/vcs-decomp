extern int g_arr[5];
extern void* svc_3434;
extern "C" void fn_6189c(void*, void*, int, int*);
extern "C" void fn_36172c(void);
extern "C" void* fn_1e8170(void*, int);
extern "C" void fn_1e8260(void*);
extern "C" void fn_5e890(void*, void*, int);
struct V4f { float x,y,z,w; };
extern "C" int fn_1e7fb4(void*, void*, float);
extern "C" int f_887e1a4(void* self) {
    fn_6189c(self, (char*)self+16, 3, g_arr);
    V4f v;
    v.x = *(float*)&g_arr[0];
    v.y = *(float*)&g_arr[1];
    v.z = *(float*)&g_arr[2];
    float w = *(float*)&g_arr[3];
    if(!svc_3434) fn_36172c();
    g_arr[0] = fn_1e7fb4(svc_3434, &v, w);
    fn_5e890(self, (char*)self+16, 1);
    return 0;
}
