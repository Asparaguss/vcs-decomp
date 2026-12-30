extern "C" {
extern unsigned char f6a8_f8624[8];
extern unsigned f6a8_a[8];
extern unsigned f6a8_b[8];
int func_088ca6a8(unsigned x, unsigned char i)
{
    if (f6a8_f8624[i] == 0 && (f6a8_a[i] != (unsigned)-1 || f6a8_b[i] != 0))
        return 1;
    return 0;
}
}
