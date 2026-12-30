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
extern "C" int addLinkQuad(Radar*, int, void*);
extern "C" int validateLink(Radar*, int);
extern "C" int addLinkQuadFlag(Radar* self, int kind, void* src)
{
    float tmp[4];
    Vector q;
    volatile Quad* p = &q.q;
    *p = *(Quad*)src;
    int r = addLinkQuad(self, kind, (void*)&q);
    if (r == -1)
        return -1;
    int idx = validateLink(self, r);
    self->link[idx].flags |= 8;
    return r;
}
