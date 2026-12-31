typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x, y, z, w; };
union Vector { V4 v; Quad q; };
struct RadarLink {
    int word0; int kind; int handle;
    Byte preQuad[4];
    Vector quad;
    signed char flags;
    Byte pad[3];
    float f660;
    Byte alpha;
    signed char marker;
    unsigned short half;
    Byte b44; Byte rest[3];
};
struct Radar { Byte pre[624]; RadarLink link[75]; };
extern "C" int worldRadar(Radar*, int);
extern "C" int addLink(Radar* self, int kind, int handle, int word0, int flagbits)
{
    unsigned idx = 0;
    while ((self->link[idx].flags & 4) && idx < 75u) idx++;
    if (idx < 75u) {
        self->link[idx].kind = kind;
        self->link[idx].word0 = word0;
        self->link[idx].flags |= 2;
        self->link[idx].flags |= 4;
        self->link[idx].flags &= ~1;
        self->link[idx].flags &= ~8;
        self->link[idx].flags &= ~0x10;
        self->link[idx].f660 = 1.0f;
        self->link[idx].handle = handle;
        self->link[idx].alpha = 1;
        self->link[idx].flags = (self->link[idx].flags & ~0xE0) | ((((Byte)flagbits) & 7) << 5);
        self->link[idx].marker = 0;
        return worldRadar(self, idx);
    }
    return -1;
}
