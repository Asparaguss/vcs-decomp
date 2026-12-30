typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898c008(B* p0)
{
    int a = 0;
    if (((short *)p0)[22] == 0 && ((short *)p0)[47] != 0)
        a = 1;
    int b = 0;
    if (((short *)p0)[20] == 0 && ((short *)p0)[45] != 0)
        b = 1;
    U y = (B)b;
    U x = (B)a;
    return (x | y) != 0;
}
