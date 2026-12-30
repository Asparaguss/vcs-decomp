typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08906e5c(B* p0, B* p1)
{
    int v = ((int *)p0)[0x22d];
    switch (v) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 24:
    case 25:
    case 33:
    case 34:
    case 35:
    case 36:
    case 55:
        return 1;
    case 16:
        return (((U *)p1)[2] & 0x10) != 0;
    default:
        return 0;
    }
}
