typedef unsigned char Byte;
struct Point { float x, y; };
struct Radar { Byte pad[6840]; float size; };
extern "C" {
extern float gRadarOffsetX;
extern float gRadarOffsetY;
extern float gRadarSin;
extern float gRadarCos;
void worldRadar(Radar* r, Point* out, Point* in, float scale) {
 union { Point p; float f[2]; } u; Point& t = u.p;
 float tx = in->x * scale;
 float ty = in->y * scale;
 u.f[0] = tx; u.f[1] = ty;
 if (scale == 1.0f) {
  tx = tx - gRadarOffsetX; ty = ty - gRadarOffsetY;
  u.f[0] = tx; u.f[1] = ty;
 } else {
  tx = tx - (gRadarOffsetX + -1.5f); ty = ty - (gRadarOffsetY + -5.0f);
  u.f[0] = tx; u.f[1] = ty;
 }
 tx = tx * (1.0f / r->size); ty = ty * (1.0f / r->size);
 u.f[0] = tx; u.f[1] = ty;
 float s = gRadarSin; float c = gRadarCos;
 float ox = tx * c + ty * s;
 float oy = c * ty - s * tx;
 out->x = ox; out->y = oy;
}
}
