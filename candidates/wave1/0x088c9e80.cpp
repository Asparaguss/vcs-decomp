extern "C" {
extern unsigned e80_a[8];
extern unsigned e80_b[8];
extern unsigned char e80_c[8];
extern unsigned char e80_d[8];
extern unsigned char e80_e[8];
void sub_0880c5cf8(unsigned char*, unsigned char, unsigned);
void func_088c9e80(unsigned char* self, unsigned char i, unsigned x, unsigned y, unsigned z)
{
    e80_a[i] = y;
    e80_b[i] = z;
    e80_c[i] = 0;
    e80_d[i] = 1;
    e80_e[i] = 0;
    sub_0880c5cf8(self, i, x);
}
}
