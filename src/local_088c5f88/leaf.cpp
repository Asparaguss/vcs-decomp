typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_088c5f88(B* p0, U p1, B* p2, B* p3, B* p4, B* p5)
{
  B c;
  U v;
  ((U*)p0)[14] = p1;
  ((U*)p0)[17] = 0x2ee0;
  p0[0x3c] = 0;
  c = *p2;
  *p2 = (B)(c + 1);
  ((U*)p0)[13] = c;
  *p5 = 1;
  v = ((U*)p0)[6583];
  ((U*)p0)[16] = 2;
  ((float*)p0)[21] = 0.0f;
  ((float*)p0)[22] = 30.0f;
  *p3 = (B)((v % 26) + 100);
  *(float*)p4 = 900.0f;
  ((U*)p0)[20] = 1;
  p0[0x3d] = 0;
  p0[0x5c] = 1;
  p0[0x71] = 1;
}
