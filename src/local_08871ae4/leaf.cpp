typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08871ae4(B* p0, U p1)
{
    U *base = (U *)p0;
    base[2] = base[7] + ((int)(base[2] - p1) / 8) * 8;
    U *node = (U *)base[18];
    while (node != 0) {
        node[2] = base[7] + ((int)(node[2] - p1) / 8) * 8;
        node = (U *)node[0];
    }
    U *entry = (U *)base[10];
    while (entry <= (U *)base[5]) {
        entry[1] = base[7] + ((int)(entry[1] - p1) / 8) * 8;
        entry[0] = base[7] + ((int)(entry[0] - p1) / 8) * 8;
        entry += 6;
    }
    base[3] = *(U *)base[5];
}
