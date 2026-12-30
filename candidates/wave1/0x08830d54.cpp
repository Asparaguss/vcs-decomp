struct Bits { unsigned char b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1; };
struct S { char pad[0x9a]; Bits bits; };
extern "C" void setBit0_08830d54(S* p, unsigned char v) {
    p->bits.b0 = v;
}
