namespace clean_radar_edits {
// Packed handles are the sentinel or refer to one of 75 slots.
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

extern "C" void setLinkFlag8(Radar* self, int packed, Byte v)
{
    int idx = validateLink(self, packed);
    if (idx != -1)
        self->link[idx].flags = (self->link[idx].flags & ~8) | ((v & 1) << 3);
}

extern "C" void setLinkMarker(Radar* self, int packed, int v)
{
    int idx = validateLink(self, packed);
    if (idx == -1) return;
    self->link[idx].marker = v;
}

extern "C" void setLinkWord(Radar* self, int packed, int v)
{
    int idx = validateLink(self, packed);
    if (idx == -1) return;
    self->link[idx].word0 = v;
}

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

extern "C" void setLinkAlpha(Radar* self, int packed, int v)
{
    int idx = validateLink(self, packed);
    if (self->flag6851)
        v = 1;
    if (idx == -1) return;
    self->link[idx].alpha = v;
}

extern "C" void setLinkFlagE0(Radar* self, int packed, int v)
{
    int idx = validateLink(self, packed);
    if (idx == -1) return;
    self->link[idx].flags = (self->link[idx].flags & ~0xE0) | ((((Byte)v) & 7) << 5);
}
}
