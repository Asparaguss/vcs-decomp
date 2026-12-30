typedef unsigned U;
typedef unsigned char Byte;
struct G { U pad[2]; int f8; };
extern G* g_08bd20d8;
extern "C" int call_0362a58(G*, int);
Byte inRange_0882b45c(U arg){
    if(!arg) return 0;
    int r = call_0362a58(g_08bd20d8, arg);
    U ok = 0;
    if(r >= 0 && g_08bd20d8->f8 >= r) ok = 1;
    return ok;
}
