
typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct V4_88315fc { float x,y,z,w; };
union Vector_88315fc { V4_88315fc v; Quad q; };
struct S_88315fc {
    unsigned char pad0[48];
    Vector_88315fc vec48;
    unsigned char pad1[112-64];
    Vector_88315fc vec112;
};
extern "C" void sub_8db8c(S_88315fc*, int);
extern "C" void sub_5ba28(S_88315fc*, float, float, float);
extern "C" void sub_5c094(S_88315fc*, float, float, float);
extern "C" void sub_26269c(S_88315fc*, float, float, float);
extern "C" void sub_2dbf8(S_88315fc*);
extern "C" void sub_8da2c(S_88315fc*);
extern "C" void f_88315fc(S_88315fc* arg0, const Vector_88315fc* arg1) {
    S_88315fc* self = arg0;
    const Vector_88315fc* src = arg1;
    sub_8db8c(self, 2);
    float x = src->v.x; float y = src->v.y; float z = src->v.z;
    self->vec48.v.x = x; self->vec48.v.y = y; self->vec48.v.z = z;
    volatile float qd[4];
    Vector_88315fc origin;
    Quad location = static_cast<const volatile Vector_88315fc*>(&self->vec48)->q;
    Vector_88315fc* destination = &origin;
    destination->q = location;
    float zero = 0.0f;
    sub_5ba28(self, zero, zero, zero);
    sub_5c094(self, origin.v.x, origin.v.y, origin.v.z);
    sub_26269c(self, zero, zero, zero);
    Vector_88315fc reset;
    reset.v.x = zero; reset.v.y = zero; reset.v.z = zero;
    const Vector_88315fc* source = &reset;
    Quad location2 = static_cast<const volatile Vector_88315fc*>(source)->q;
    Vector_88315fc* destination2 = &self->vec112;
    destination2->q = location2;
    sub_2dbf8(self);
    sub_8da2c(self);
}
