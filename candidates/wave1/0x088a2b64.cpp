extern void** g_table;
extern int g_limit;
extern int g_other;
extern unsigned char g_flag;
extern "C" void callee_029dba4(void*, void*, void*);
extern "C" void callee_02cc934(void*);
struct Obj { char pad[86]; short idx; };
extern "C" void f_88a2b64(Obj* self){
    short i = self->idx;
    void* obj = 0;
    if (i < g_limit) obj = g_table[i];
    callee_029dba4(obj, (char*)self+548, (char*)self+552);
    *(int*)((char*)self+652) = g_other + 3000;
    if (g_flag == 0) callee_02cc934(self);
}
