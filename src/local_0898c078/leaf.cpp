typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898c078(B* p0)
{
    B x = ((short *)p0)[0x16] != 0 && ((short *)p0)[0x2f] == 0;
    B y = ((short *)p0)[0x14] != 0 && ((short *)p0)[0x2d] == 0;
    return (x | y) != 0;
}
