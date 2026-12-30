typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" void sub_1ad6e4(Quad* out, B* p, H v, B* self);
extern "C" void sub_107e50(B* self, int n);
extern "C" int sub_10944c(B* self);
extern "C" void leaf_0890713c(B* self)
{
    if (((U*)self)[117] & 0x80000) {
        U old = ((U*)self)[117] & 0xfff7ffff;
        ((float*)self)[564] += 3.1415927410125732421875f;
        ((U*)self)[117] = old;
        ((float*)self)[565] = ((float*)self)[564];
    }
    if (((B**)self)[288] != 0 &&
        ((B*)((B**)self)[288])[564] != 0 &&
        ((H*)self)[1137] != 0) {
        U mask = 0;
        switch (((H*)self)[1137]) {
        case 8: mask = 4; break;
        case 10: mask = 1; break;
        case 11: mask = 2; break;
        case 9: mask = 8; break;
        }
        if ((((B*)((B**)self)[288])[564] & mask) != 0 &&
            ((U*)self)[549] != 8) {
            Quad q;
            Quad* qp = &q;
            sub_1ad6e4(qp, ((B**)self)[288], ((H*)self)[1137], self);
            Quad t1;
            volatile Quad* pt1 = &t1;
            (void)pt1;
            Quad t2;
            volatile Quad* pt2 = &t2;
            (void)pt2;
            Quad dummy;
            volatile Quad* dp = &dummy;
            (void)dp;
            float len2;
            asm volatile(
                ".set noreorder\n\t"
                "lv.q C000, 0(%1)\n\t"
                "addiu $a0, $sp, 32\n\t"
                "sv.q C000, 0($a0)\n\t"
                "addiu $a1, $s0, 48\n\t"
                "lv.q C000, 0($a1)\n\t"
                "lv.q C010, 0($a0)\n\t"
                "vsub.t C000, C000, C010\n\t"
                "sv.q C000, 0(%1)\n\t"
                "lv.q C000, 0(%1)\n\t"
                "addiu $a0, $sp, 48\n\t"
                "sv.q C000, 0($a0)\n\t"
                "lv.q C000, 0($a0)\n\t"
                "vdot.t S700, C000, C000\n\t"
                "mfv $a0, S700\n\t"
                "mtc1 $a0, %0\n\t"
                ".set reorder\n\t"
                : "=f"(len2) : "r"(qp) : "memory");
            if (len2 < 0.25f) {
                sub_107e50(self, 2);
                return;
            }
        }
    }
    if (((U*)self)[561] != 1) {
        if (!sub_10944c(self)) sub_107e50(self, 1);
    }
    float d0 = 0.0f, d1 = 0.0f;
    volatile float* p0 = &d0;
    volatile float* p1 = &d1;
    (void)p0; (void)p1;
    ((float*)self)[485] = 0.0f;
    ((float*)self)[486] = 0.0f;
}
