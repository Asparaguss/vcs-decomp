
typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned U;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x,y,z,w; };
union Point { V4 v; Quad q; };
extern "C" {
extern const U vtable_08ba513c[];
struct Obj {
    Byte b0; Byte pad[3]; const U* vt; Byte pad2[8];
    Point p1; Byte b20; Byte pad3[15];
    Point p2; Point p3; Point p4;
    float f; Half h; Byte b;
};
Obj* initializeBase_088236b8(Obj* self,const Point* p1,U b20,const Point* p2,const Point* p3,const Point* p4,float f,U b,U h){
    self->b0=0;
    self->vt=vtable_08ba513c;
    static_cast<volatile Point*>(&self->p1)->q=p1->q;
    self->b20=b20;
    static_cast<volatile Point*>(&self->p2)->q=p2->q;
    static_cast<volatile Point*>(&self->p3)->q=p3->q;
    static_cast<volatile Point*>(&self->p4)->q=p4->q;
    self->f=f;
    self->h=h;
    self->b=b;
    return self;
}
}
