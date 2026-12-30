typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_089ec510(B* p0)
{
    switch (((int *)p0)[2]) {
    case 1:
        return (float)((int *)p0)[3] * 0.5f;
    case 2:
        return (float)((int *)p0)[3] / 3.0f;
    case 3:
        return (float)((int *)p0)[3] * 0.25f;
    default:
        return 0.0f;
    }
}
