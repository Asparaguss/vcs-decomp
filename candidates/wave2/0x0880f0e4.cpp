typedef unsigned char Byte;
struct Radar { Byte pad[0x1ac0]; Byte alpha; Byte pad2[2]; Byte flag; };
extern "C" int radarAlphaLevel(Radar* r, float v) {
    if (r->flag) return 255;
    if (v <= 1.0f) return 255;
    if (v <= 10.0f) {
        float t = (v - 1.0f) / 9.0f;
        int x = (int)(t * 128.0f) & 0xff;
        int y = (int)((1.0f - t) * 255.0f) & 0xff;
        float a = r->alpha / 255.0f;
        return (int)((float)((x + y) & 0xff) * a) & 0xff;
    }
    return 128;
}
