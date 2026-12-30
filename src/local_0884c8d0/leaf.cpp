typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_0884c8d0_p0 { B pad0[16]; B field16; B field17; B field18; B field19; B field20; B pad21[1]; B field22; B pad23[5]; U field28; B pad32[24]; U field56; B pad60[96]; B field156; };
extern "C" void leaf_0884c8d0(Layout_0884c8d0_p0* p0, U p1)
{
    p0->field28 = 0;
    p0->field18 = 0;
    p0->field17 = 0;
    p0->field19 = 0;
    p0->field20 = 0;
    p0->field22 = 0;
    p0->field16 = 0;
    p0->field156 = 0;
    p0->field56 = (U)p1;
}
