typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct V4_8831c30 { float x,y,z,w; };
union Vector_8831c30 { V4_8831c30 v; Quad q; };
struct Sub_8831c30 { unsigned char pad[48]; float x,y,z; };
struct Elem_8831c30 { unsigned char pad[80]; Sub_8831c30 sub; };
struct S_8831c30 {
    unsigned char pad[1264];
    Elem_8831c30* arr[1];
};
extern "C" void sub_16f700(Elem_8831c30*);
extern "C" void f_8831c30(S_8831c30* self, int idx, Quad* out) {
    if (self->arr[idx]) {
        Elem_8831c30* e = self->arr[idx];
        sub_16f700(e);
        volatile Sub_8831c30* sub = &e->sub;
        Vector_8831c30 v;
        v.v.x = sub->x;
        v.v.y = sub->y;
        v.v.z = sub->z;
        *out = v.q;
    }
}
