typedef unsigned U;
extern "C" {
extern U stat_08bb3d28;
extern U D_08bb3b4c;
extern U D_08bb3c88;
void opcodeAction_089910c8(U);
void clearByte_089672cc(U);
int fn_0888640c(){
    opcodeAction_089910c8(++stat_08bb3d28);
    D_08bb3c88=D_08bb3b4c;
    clearByte_089672cc(D_08bb3b4c);
    return 0;
}
}
