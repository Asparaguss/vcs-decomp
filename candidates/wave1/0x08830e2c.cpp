// US VCS candidate. Provisional name.
typedef unsigned Word;
typedef unsigned char Byte;
typedef unsigned short Half;
struct S_8830e2c {
    unsigned char pad0[72];
    unsigned int field48;
    unsigned char pad1[558 - 76];
    Half field22e;
};
extern "C" Byte f_8830e2c(S_8830e2c* a0) {
    Word r = 0;
    int v = a0->field22e;
    if (v != 0 && v != 0xffff && (a0->field48 & 0x1f0) != 0x50)
        r = 1;
    return r;
}
