struct S {
    char pad0[464];
    int field464;
    short field468;
    short field470;
    char pad1[4];
    unsigned char field476;
    char pad2[5];
    signed char field482;
};
extern "C" {
extern int gValue;
extern unsigned short gCount;
}
extern "C" void f(S* s){
    if (s && s->field476 == 2) {
        s->field476 = 3;
        s->field464 = gValue + 0x1312d00;
        s->field470 = -1;
        s->field482 &= ~0x80;
        unsigned short t = gCount + 1;
        gCount = t;
    }
}
