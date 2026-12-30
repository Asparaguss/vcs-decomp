typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_088305d8_p0 { float field0; float field4; float field8; };
extern "C" U leaf_088305d8(Layout_088305d8_p0* p0, float scalar0, float scalar1, float scalar2)
{
    p0->field0 = scalar0;
    p0->field4 = scalar1;
    p0->field8 = scalar2;
    return (U)p0;
}
