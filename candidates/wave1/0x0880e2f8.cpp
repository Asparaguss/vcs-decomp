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
extern "C" int validateLink(Radar*, int);
extern "C" void setLinkFlag2(Radar* self, int packed, int v)
{
    int idx = validateLink(self, packed);
    if (idx == -1) return;
    if (v == 1) {
        self->link[idx].flags &= ~2;
        return;
    }
    self->link[idx].flags |= 2;
}
