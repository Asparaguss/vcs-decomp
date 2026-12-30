typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Layout_088b5bcc_p0 { B pad0[8]; signed char field8; };
extern "C" void leaf_088b5bcc(Layout_088b5bcc_p0* p0, B p1)
{ p0->field8 = (p0->field8 & ~1u) | ((p1 & 1u) << 0); }
