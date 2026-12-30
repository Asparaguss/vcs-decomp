extern "C" unsigned int* cmdList __attribute__((section(".bss")));
extern "C" void func_8861824(int x, int y, int w, int h)
{
    *cmdList = 0xd4000000u | ((unsigned)(y & 0x3ff) << 10) | (unsigned)(x & 0x3ff);
    ++cmdList;
    unsigned x2 = x + w;
    unsigned y2 = y + h;
    *cmdList = 0xd5000000u | ((y2 & 0x3ff) << 10) | (x2 & 0x3ff);
    ++cmdList;
}
