typedef unsigned int U; typedef unsigned char B;
extern "C" unsigned int gp_7660;
extern "C" unsigned int sub_10bf5c(B* self);
extern "C" void sub_10bf54(B* self, int a1);
extern "C" int sub_10c7ec(B* self);
extern "C" void sub_10c8e8(B* self);
extern "C" void sub_10c870(B* self);
extern "C" int sub_112abc(B* self);
extern "C" void sub_204ae0(B* self);
extern "C" void sub_107488(B* self);
extern "C" void sub_10c1cc(B* self, void* p);
extern "C" float sub_10c7c4(B* self);
extern "C" int sub_10c4f0(B* self);
extern "C" void sub_118a20(B* self, void* p, B* a2, int a3, float f, int a5, int a6);
extern "C" void leaf_0890787c(B* self)
{
    if (sub_10bf5c(self) != 0 && sub_10bf5c(self) < gp_7660) {
        sub_204ae0(self);
        sub_107488(self);
        sub_10bf54(self, 0);
        return;
    }
    if (sub_10c7ec(self) != 0) {
        sub_204ae0(self);
        sub_107488(self);
        sub_10bf54(self, 0);
        return;
    }
    sub_10c8e8(self);
    sub_10c870(self);
    if (sub_112abc(self) != 0) {
        if (sub_10c7ec(self) != 0) {
            sub_204ae0(self);
            sub_107488(self);
            int s1 = sub_10bf5c(self) - gp_7660;
            char buf[16];
            sub_10c1cc(self, buf);
            float f = sub_10c7c4(self);
            B* p = ((B**)self)[312];
            int v = sub_10c4f0(self);
            int t0 = ((U*)self)[284];
            sub_118a20(self, buf, p, v, f, t0, s1);
        }
    }
}
