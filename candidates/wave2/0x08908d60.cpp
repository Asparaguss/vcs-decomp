extern "C" {
struct Self_8908d60;
struct Obj_8908d60 {
    char pad[36];
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3(Self_8908d60*);
};
struct Base_8908d60 {
    char pad[92];
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual Obj_8908d60* m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30(int);
};
struct Self_8908d60 : Base_8908d60 {
    char pad1[1136 - 96];
    void* p1136;
    char pad2[2228 - 1140];
    int state;
};
void sub_10b994(Self_8908d60*);
void sub_28f004(void*, void**);
void sub_107488(Self_8908d60*);
void sub_104e78(Self_8908d60*, int);

void f_8908d60(Self_8908d60* self, int state)
{
    int old = self->state;
    if (state == self->state) return;
    switch (old) {
    case 0x2c: sub_10b994(self); break;
    case 11:
        if (self->p1136) {
            if (self->p1136) sub_28f004(self->p1136, &self->p1136);
            self->p1136 = 0;
        }
        sub_107488(self);
        break;
    }
    if (state == 0x32) sub_104e78(self, 0x32);
    if (state == 0x11) {
        Obj_8908d60* o = self->m26();
        o->o3(self);
    }
    self->state = state;
    self->m30(0);
}
}
