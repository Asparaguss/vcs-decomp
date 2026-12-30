typedef unsigned char Byte;
struct RadarLink {
    int word0; int kind; int handle;
    Byte prefix[0x14];
    signed char flags;
    Byte pad[7];
    Byte alpha;
    signed char marker;
    unsigned short half;
    Byte b44; Byte rest[3];
};
struct Radar { Byte pre[624]; RadarLink link[75]; };
extern "C" int validateLink(Radar* self, int packed)
{
    if (packed == -1)
        return -1;
    unsigned idx = packed & 0xffff;
    unsigned tag = ((unsigned)packed & 0xffff0000u) >> 16;
    if (tag == self->link[idx].half)
        return (int)idx;
    return -1;
}
