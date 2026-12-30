// One-shot registration of a large absolute-owned global and three small
// gp-relative globals with the service entry points.
typedef unsigned U;
extern "C" {
extern char g_absolute_08804d3c[];
extern int g_gp_a_08804d3c;
extern int g_gp_b_08804d3c;
extern int g_gp_c_08804d3c;
void registerOwner_00000bec(void*);
void registerAux_0035c680(void*);
void registerEntries_0022d2b4(void*, void*, void*, U);

void initRegistration_08804d3c() {
    registerOwner_00000bec(g_absolute_08804d3c);
    registerAux_0035c680(&g_gp_a_08804d3c);
    registerEntries_0022d2b4(&g_gp_b_08804d3c, &g_gp_c_08804d3c,
                             g_absolute_08804d3c, 0x60);
}
}
