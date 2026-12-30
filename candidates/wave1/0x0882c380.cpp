typedef unsigned U;
typedef unsigned short Half;
struct Obj { U pad[117]; Half gap; short f470; };
extern int g_limit;
extern U* g_arr;
extern "C" void call_0db74c(void*);
void f(Obj* self, int idx){
    short s = idx;
    self->f470 = s;
    void* p = 0;
    if(idx < g_limit) p = (void*)g_arr[idx];
    call_0db74c(p);
}
