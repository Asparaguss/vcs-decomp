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
struct Radar { Byte pre[624]; RadarLink link[75]; Byte to6851[6851 - 4224]; Byte flag6851; };
extern "C" int validateLink(Radar*, int);
extern "C" void setLinkAlpha(Radar* self, int packed, int v)
{
    int idx = validateLink(self, packed);
    if (self->flag6851)
        v = 1;
    if (idx == -1) return;
    self->link[idx].alpha = v;
}
