// US VCS service activation. Names are provisional.
extern "C" {
unsigned query_0848d8(void*, unsigned);
}
extern unsigned serviceTable_02bd60[];
typedef unsigned char B;

extern "C" void f_08888008(B* p0)
{
    if (query_0848d8(p0, 0x17)) {
        p0[1540] = 1;
        ((unsigned*)p0)[384] = serviceTable_02bd60[6];
    }
}
