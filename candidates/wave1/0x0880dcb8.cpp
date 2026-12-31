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
extern "C" void setRadarFlag(Radar*, unsigned, Byte);
extern "C" void clearAllLinks(Radar* self)
{
    int i = 0;
    while (i < 75) {
        setRadarFlag(self, i, 0);
        self->link[i].flags &= ~4;
        self->link[i].flags &= ~16;
        self->link[i].kind = 0;
        self->link[i].flags &= ~224;
        self->link[i].marker = 0;
        i++;
    }
}
