typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b6a5dc(B* p0)
{
    if (((B**)p0)[3]) {
        p0 = ((B**)p0)[3];
        while (((B**)p0)[2])
            p0 = ((B**)p0)[2];
    } else {
        B* parent = ((B**)p0)[1];
        while (p0 == ((B**)parent)[3]) {
            p0 = parent;
            parent = ((B**)parent)[1];
        }
        if (((B**)p0)[3] != parent)
            p0 = parent;
    }
    return (U)p0;
}
