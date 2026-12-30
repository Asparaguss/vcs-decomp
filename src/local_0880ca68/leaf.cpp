typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0880ca68(B* p0)
{
    float x = ((float *)p0)[0];
    if (x < -1.0f || !(x <= 1.0f))
        return 0;
    float y = ((float *)p0)[1];
    if (y < -1.0f || !(y <= 1.0f))
        return 0;
    return 1;
}
