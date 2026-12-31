typedef unsigned U;
extern U g_08c01e90;
extern U g_08c01ea8;
extern U g_08c01e8c;
extern char table_0836180[];
extern char table_0849180[];
extern "C" void call_05d668(U, U);
extern "C" U call_02ea610(void*, U, U, U);
extern "C" void call_02ea8e0(U, void*, U);
extern "C" void call_02ea8d0();
void init_08827af8(){
    U state = 0x100;
    if(g_08c01e90 != state){
        call_05d668(1, g_08c01ea8);
        call_05d668(8, 5);
        call_05d668(9, 6);
        if(call_02ea610(table_0836180 + 0x1800, g_08c01e90 - state, 0, 1)){
            call_02ea8e0(3, table_0849180 + 0x400, g_08c01e8c - 0x200);
            call_02ea8d0();
        }
        g_08c01e90 = state;
        g_08c01e8c = 0x200;
    }
}
