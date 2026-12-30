typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b00e18(B* p0)
{
    switch (((short *)p0)[0x2b]) {
    case -0x3e0:
    case -0x3a7:
    case -0x3a6:
    case 0xbf:
    case 0xc1:
    case 0xc2:
    case 0xcf:
    case 0xdb:
    case 0xe3:
    case 0xea:
    case 0xf4:
    case 0x10c:
        return 1;
    case 0xcc:
        return 1;
    default:
        return 0;
    }
}
