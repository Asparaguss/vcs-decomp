extern "C" {
struct Big { char pad[256]; };
extern Big obj_08823250;
extern unsigned char table[8];
unsigned readWord_08adc734(void*);
}
extern "C" void sub_08874808(int unused, int mode)
{
    int m = mode + 1;
    if (m >= 3) m = 0;
    if (m < 0) m = 2;
    if (m == 2) {
        unsigned idx = readWord_08adc734(&obj_08823250);
        if (table[idx]) m |= 0x80;
    }
    *((signed char*)&obj_08823250 + 56) = (signed char)m;
}
