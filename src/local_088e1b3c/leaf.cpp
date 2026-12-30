typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_088e1b3c_p0 { B pad0[16424]; U field16424; U field16428; };
extern "C" int leaf_088e1b3c(Layout_088e1b3c_p0* p0)
{
    return (int)(*(U*)(p0->field16428 + 0) - *(U*)(p0->field16424 + 0));
}
