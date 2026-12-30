typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_089c7150_p0 { B pad0[40]; float field40; float field44; };
struct Layout_089c7150_p1 { float field0; float field4; };
extern "C" void leaf_089c7150(Layout_089c7150_p0* p0, Layout_089c7150_p1* p1)
{
    p0->field40 = p1->field0;
    p0->field44 = p1->field4;
}
