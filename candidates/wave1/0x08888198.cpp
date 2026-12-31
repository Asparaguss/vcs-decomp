extern "C" {
void call_08616c();
}
extern unsigned char stateByte_bundle38;
typedef unsigned char B;
extern "C" void f_08888198(B* p0)
{
    unsigned char tag = 0x71;
    if (p0[0] && !p0[2] && p0[1400] == 2) {
        if (p0[9]) {
            stateByte_bundle38 = 0;
            p0[8] = 0x71;
            p0[9] = 0;
            p0[1403] = tag;
            p0[1397] = 0x71;
            p0[1398] = 0x71;
        }
        call_08616c();
    }
}
