struct Mgr_efdc { char pad0[8]; int count; };
extern Mgr_efdc* g_mgr_efdc;
extern "C" int fn_3633b0(Mgr_efdc*, void*);
extern "C" unsigned char f_887efdc(void* self) {
    int i = fn_3633b0(g_mgr_efdc, self);
    int r = 0;
    if (i >= 0 && i < g_mgr_efdc->count) r = 1;
    return (unsigned char)r;
}
