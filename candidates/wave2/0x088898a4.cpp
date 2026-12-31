typedef unsigned char B;
extern "C" {
void* call_0c23c0(unsigned);
int call_085b04(void*, void*);
int call_085c04(void*, void*);
void call_0364290();
int call_0b1bec(void*);
void call_0361e44();
int call_01c2f60(void*);
}
extern unsigned char sym_01f3f0[];
extern void* gp_ptr_a;
extern void* gp_ptr_b;
extern "C" unsigned char f_088898a4(B* p0)
{
    {
        B* q = (B*)call_0c23c0((unsigned)sym_01f3f0);
        if (q) {
            if (call_085b04(p0, q)) return 9;
            if (call_085c04(p0, q)) return 0x20;
            if (!gp_ptr_a) call_0364290();
            if (call_0b1bec(gp_ptr_a)) return 0x6f;
            unsigned char c = q[695];
            if (c != 0x6f) return q[695];
            if (!gp_ptr_b) call_0361e44();
            return call_01c2f60(gp_ptr_b);
        }
        return 9;
    }
}
