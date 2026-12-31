typedef unsigned char Byte;
struct F2 { float x, y; };
struct Radar {
    char pad[4224];
    F2 table[3][100];
};
extern "C" void addPoint(Radar* r, int idx, const F2* in)
{
    float v[2];
    float max[2];
    max[0] = 3.4028234663852886e38f;
    max[1] = 3.4028234663852886e38f;
    F2* p = &r->table[idx][0];
    Byte miss;
    F2* q;
    while ((q = p, miss = !(Byte)(max[0] == q->x && max[1] == q->y)))
        p++;
    float a = in->x, b = in->y;
    v[0] = a;
    v[1] = b;
    p->x = a;
    p->y = b;
}
