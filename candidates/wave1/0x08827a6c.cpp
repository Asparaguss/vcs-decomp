typedef unsigned U;
extern U g_08c1e88;      // gp 7816
extern U g_08c1e84;      // gp 7812
extern U* g_08bd1e08;    // gp -5048
extern char table_0836180[];
extern char table_0839180[];
extern "C" void call_05d668(U, U);
extern "C" U call_02ea610(void*, U, U, U);
extern "C" void call_02ea8e0(U, void*, U);
extern "C" void call_02ea8d0();
void shutdown_08827a6c(){
    if(g_08c1e88){
        call_05d668(8, 2);
        call_05d668(9, 2);
        call_05d668(1, *g_08bd1e08);
        if(call_02ea610(table_0836180, g_08c1e88, 0, 1)){
            call_02ea8e0(3, table_0839180, g_08c1e84);
            call_02ea8d0();
        }
        g_08c1e84 = 0;
        g_08c1e88 = 0;
    }
}
