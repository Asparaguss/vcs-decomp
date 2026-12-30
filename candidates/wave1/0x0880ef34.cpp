typedef unsigned char Byte;
struct Point { float x, y; };
struct Radar { Byte pad[6840]; float size; };
extern "C" {
void tileCoordinates(Radar* r, Point* out, Point* in, int x, int y) {
 ((float*)out)[0] = ((float*)in)[0] - (float)(x * 500 - 2000);
 ((float*)out)[1] = (float)((8 - y) * 500 - 2000) - ((float*)in)[1];
 ((float*)out)[0] = ((float*)out)[0] * 0.002f;
 ((float*)out)[1] = ((float*)out)[1] * 0.002f;
 ((float*)out)[0] = (((float*)out)[0] * 127.0f + 0.5f) * 0.0078125f;
 ((float*)out)[1] = (((float*)out)[1] * 127.0f + 0.5f) * 0.0078125f;
}
}
