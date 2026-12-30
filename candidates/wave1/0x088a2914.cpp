typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x,y,z,w; };
union Point { V4 v; Quad q; };
extern "C" void f_88a2914(void* self, float x, float y, float z){
    Point p; p.v.x=x; p.v.y=y; p.v.z=z;
    Quad in = p.q;
    Quad* dest = reinterpret_cast<Quad*>((char*)self+112);
    *dest = in;
}
