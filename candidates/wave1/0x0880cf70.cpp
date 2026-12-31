typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x, y, z, w; };
union Vector { V4 v; Quad q; };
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
struct Radar {
    Byte pre[624];
    RadarLink link[75];
    Byte to6840[6840-4224];
    volatile float f6840;
    volatile float f6844;
    Byte b6848;
    Byte b6849;
    Byte b6850;
    Byte to6864[6864-6851];
    Vector v6864;
    Vector v6880;
    Byte pad6896[4];
    void* list6900;
    Byte b6904, b6905, b6906, b6907;
};
extern "C" void setRadarFlag(Radar*, unsigned, Byte);
extern "C" void resetRadarTable(Radar*);
extern "C" void initRadarLinks(Radar* self)
{
    int i = 0;
    while (i < 75) {
        self->link[i].half = 1;
        setRadarFlag(self, i, 0);
        self->link[i].flags &= ~4;
        self->link[i].flags &= ~1;
        self->link[i].flags &= ~8;
        self->link[i].kind = 0;
        self->link[i].flags &= ~0xE0;
        self->link[i].marker = 0;
        self->link[i].flags &= ~0x10;
        self->link[i].b44 = 0xff;
        i++;
    }
    self->f6840 = 256.0f;
    self->f6844 = 0.0f;
    self->b6848 = 0;
    self->b6849 = 0;
    self->b6850 = 1;
    self->b6904 = 0xff;
    self->b6905 = 0xff;
    self->b6906 = 0xff;
    self->b6907 = 0xff;
    resetRadarTable(self);
    V4 v;
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    Quad q = *(Quad*)&v;
    Quad* p = &self->v6864.q;
    *p = q;
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    q = *(Quad*)&v;
    p = &self->v6880.q;
    *p = q;
}
