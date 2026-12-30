// Rendering/radar_draw.cpp — 0880ee6c. Screen-space transform: rotate by the
// cached radar angle, scale by the radar size, offset and normalise by scale.
typedef unsigned char Byte;
struct Point { float x, y; };
struct Radar { Byte pad[6840]; float size; };
extern "C" {
extern float gRadarOffsetX;   // sdata 5956
extern float gRadarOffsetY;   // sdata 5960
extern float gRadarSin;       // sdata 5964
extern float gRadarCos;       // sdata 5968
void inverseRadar(Radar* r, Point* out, const Point* in, float scale) {
    float a = gRadarSin;
    float b = gRadarCos;
    out->x = b * in->x - a * in->y;
    out->y = a * in->x + b * in->y;
    float s = r->size;
    float* o = (float*)out;
    o[0] = o[0] * s;
    o[1] = o[1] * s;
    if (scale == 1.0f) {
        out->x = out->x + gRadarOffsetX;
        out->y = out->y + gRadarOffsetY;
    } else {
        out->x = (gRadarOffsetX + -1.5f) + out->x;
        out->y = (gRadarOffsetY + -5.0f) + out->y;
    }
    out->x = out->x / scale;
    out->y = out->y / scale;
}
}
