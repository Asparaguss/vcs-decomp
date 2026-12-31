typedef unsigned U;
extern char table_0834b00[];
extern char table_08323650[];
extern U g_obj;
extern "C" void call_035cc7c(void*, U, U, void*);
extern "C" void call_035c680(void*);
void setupChannels_0882b3cc(){
    call_035cc7c(table_0834b00, 45, 128, table_08323650);
    call_035c680(&g_obj);
}
