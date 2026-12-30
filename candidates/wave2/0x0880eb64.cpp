typedef unsigned char Byte;
struct Point { float x, y; };
struct Radar {
    Byte pad[0x1ac3];
    Byte flag;
    float a;
    float b;
    float c;
};
extern "C" {
extern void* service;
void createService();
float helperA(void*);
float helperB(void*);
float helperC(void*);
float helperD(void*);
void radarScreen(Radar* r, Point* out, Point* in) {
    if (r->flag) {
        out->x = ((r->a - 240.0f) + 240.0f) + r->c * 0.56f * (in->x - -0.425609976f);
        out->y = ((r->b - 114.0f) + 114.0f) - r->c * 0.56f * (in->y - -0.1166f);
    } else {
        if (!service) createService();
        float x = helperA(service);
        if (!service) createService();
        x = x + helperC(service) * 0.5f;
        if (!service) createService();
        out->x = x + in->x * helperC(service) * 0.5f;
        if (!service) createService();
        float y = helperB(service);
        if (!service) createService();
        y = y + helperD(service) * 0.5f;
        if (!service) createService();
        out->y = y - in->y * helperD(service) * 0.5f;
    }
}
}
