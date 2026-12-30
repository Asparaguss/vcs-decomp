extern unsigned char gbase_880a2a8[];
extern unsigned char g0_880a2a8;
extern "C" int sub_182890(int, int);

extern "C" int f_880a2a8(int unused, int a1)
{
    if (g0_880a2a8 != 0)
        return 0;
    if (gbase_880a2a8[0] != 0) {
        switch (gbase_880a2a8[1400]) {
        case 0:
            if (gbase_880a2a8[1398] != 0x6d)
                break;
            return 0;
        case 2:
            return 0;
        }
    }
    return (signed char)sub_182890(a1, 0xff);
}
