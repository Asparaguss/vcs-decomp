typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_08904c10_p0 { float field0; float field4; };
struct Layout_08904c10_p1 { float field0; float field4; };
extern "C" float leaf_08904c10(Layout_08904c10_p0* p0, Layout_08904c10_p1* p1)
{
    return ((p0->field0 * p1->field0) + (p0->field4 * p1->field4));
}
