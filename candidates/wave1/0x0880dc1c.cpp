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
extern "C" void setRadarFlag(Radar*, unsigned, Byte);
extern "C" void clearLink(Radar* self, int packed)
{
    int idx = validateLink(self, packed);
    if (idx == -1) return;
    setRadarFlag(self, idx, 0);
    self->link[idx].flags &= ~4;
    self->link[idx].flags &= ~16;
    self->link[idx].kind = 0;
    self->link[idx].flags &= ~224;
    self->link[idx].marker = 0;
}
