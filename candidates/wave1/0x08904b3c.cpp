typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_08904b3c(const float* p)
{
    float x = *p;
    if (x < 0.0f)
        return -x;
    return x;
}
