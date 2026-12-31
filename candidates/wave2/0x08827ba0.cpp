typedef unsigned U;
extern U g_08c01e98;
extern U g_08c01e94;
extern U* g_08bfec4c;
extern char table_0836180[];
extern char table_0849180[];
extern "C" void call_05d668(U, U);
extern "C" U call_02ea610(void*, U, U, U);
extern "C" void call_02ea8e0(U, void*, U);
extern "C" void call_02ea8d0();
void init_08827ba0(){
    U state = 0x180;
    if(g_08c01e98 != state){
        call_05d668(1, *g_08bfec4c);
        call_05d668(8, 5);
        call_05d668(9, 6);
        if(call_02ea610(table_0836180 + 0x2400, g_08c01e98 - state, 0, 1)){
            call_02ea8e0(3, table_0849180 + 0x600, g_08c01e94 - 0x300);
            call_02ea8d0();
        }
        g_08c01e98 = state;
        g_08c01e94 = 0x300;
    }
}
