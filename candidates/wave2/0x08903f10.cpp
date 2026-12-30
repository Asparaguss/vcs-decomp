typedef unsigned U; typedef unsigned char B;
struct Obj { B pad[0x100]; };
extern "C" {
extern char sym_c5270[];
extern char sym_3a1960[];
extern char g_a, g_b, g_c;
void call_db69c(Obj*, U);
void call_35c680(void*);
void call_22d2b4(void*, void*, Obj*, U);
void leaf_08903f10() {
    Obj* s0 = (Obj*)sym_c5270;
    call_db69c(s0, 7);
    *(int*)((B*)s0 + 0x2c) = -1;
    *(void**)((B*)s0 + 0x24) = sym_3a1960;
    *(U*)((B*)s0 + 0x40) = 0;
    call_35c680(&g_a);
    call_22d2b4(&g_b, &g_c, s0, 0x28);
}
}
