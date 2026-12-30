extern "C" {
extern int g_flag;
struct Obj { char buf[16]; };
extern Obj g_obj;
extern void initObj(Obj*);
Obj* leaf_0890482c()
{
    if (!g_flag) {
        g_flag = 1;
        initObj(&g_obj);
    }
    return &g_obj;
}
}
