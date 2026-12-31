extern unsigned char gp_flag;
struct S { char pad[86]; short v; };
extern "C" int f_08889c04(void* p0, S* p1)
{
    if (p1->v == -937) {
        if (gp_flag)
            return 1;
        else
            return 0;
    }
    return 0;
}
