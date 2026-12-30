typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a8daa0(U p0, B* p1, B* p2)
{
    if (!(((float *)p1)[0] < ((float *)p2)[2]) && ((float *)p1)[0] <= ((float *)p2)[5] &&
        !(((float *)p1)[1] < ((float *)p2)[3]) && ((float *)p1)[1] <= ((float *)p2)[6] &&
        !(((float *)p1)[2] < ((float *)p2)[4]) && ((float *)p1)[2] <= ((float *)p2)[7])
        return 1;
    return 0;
}
