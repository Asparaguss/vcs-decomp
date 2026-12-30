typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_08905a44_p1 { float field0; float field4; float field8; };
struct Layout_08905a44_p0 { B pad0[48]; float field48; float field52; float field56; };
extern "C" void leaf_08905a44(Layout_08905a44_p0* p0, Layout_08905a44_p1* p1)
{
    float value0 = p1->field0;
    float value1 = p1->field4;
    float value2 = p1->field8;
    p0->field48 = value0;
    p0->field52 = value1;
    p0->field56 = value2;
}
