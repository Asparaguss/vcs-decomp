typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08819688(U p0, U p1)
{
    U base = p0 + 0x104;
    U offset = p1 * 0x1c;
    U *node = *(U **)(base + offset);
    while (node) {
        U *obj = (U *)node[1];
        if ((B)((obj[0x48 / 4] & 0xe) == 6) && obj[0x894 / 4])
            return 0;
        node = (U *)node[0];
    }
    return 1;
}
