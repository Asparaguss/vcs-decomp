typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b01ba4(B* p0)
{
    switch (((short *)p0)[0x2b]) {
    case 0xbf:
    case 0xc1:
    case 0xcc:
    case 0xcf:
    case 0xda:
    case 0xdb:
    case 0xea:
    case 0xf6:
    case 0x10c:
        return 1;
    default:
        return 0;
    }
}
