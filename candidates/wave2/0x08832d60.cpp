// US VCS candidate. Provisional name.
struct Vec2_8832d60 { float x; float y; };
struct S_8832d60 {
    unsigned char pad0[16];
    Vec2_8832d60 v;
    unsigned char pad1[72 - 24];
    int flags;
    unsigned char pad2[448 - 76];
    float a;
    float b;
    float c;
    unsigned char pad3[533 - 460];
    unsigned char mode;
    unsigned char pad4[535 - 534];
    signed char sub;
    unsigned char pad5[1716 - 536];
    float angle;
};
extern "C" float sub_160540(float, float);
extern "C" void f_8832d60(S_8832d60* self, unsigned char a1, float a2, float a3, float a4) {
    self->mode = 0x16;
    self->a = a2;
    self->b = a3;
    self->c = a4;
    signed char c = (signed char)a1;
    self->sub = c;
    self->flags = (self->flags & ~0x1f0) | 0x30;
    if (self->angle == 0.0f) {
        Vec2_8832d60* v = &self->v;
        float x = v->x;
        float y = v->y;
        float ang = sub_160540(y, x);
        ang = ang < 0.0f ? ang + 6.283185482f : ang;
        self->angle = ang;
    }
}
