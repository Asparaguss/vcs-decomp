typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_088c8e10(B* p0)
{
  float t = (((float*)p0)[19] / 180.0f) * 10950.0f;
  if (t < 2147483648.0f)
    return (U)(int)t + 0x5622u;
  U v = (U)(int)(t - 2147483648.0f) + ((U)0x8000 << 16);
  return v + 0x5622u;
}
