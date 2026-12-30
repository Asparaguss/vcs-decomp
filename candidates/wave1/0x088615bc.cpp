extern "C" int func_8861510(int kind, int* primary, int* extra);
extern "C" int kindA;
extern "C" int kindB;
extern "C" unsigned int* cmdList __attribute__((section(".bss")));
extern "C" void func_88615bc()
{
    int a, b, c, d;
    func_8861510(kindA, &a, &c);
    func_8861510(kindB, &b, &d);
    unsigned bb = b, aa = a, cc = c, dd = d;
    *cmdList = ((bb << 4) | aa) | 0xdf000000u;
    ++cmdList;
    *cmdList = (cc & 0xffffffu) | 0xe0000000u;
    ++cmdList;
    *cmdList = (dd & 0xffffffu) | 0xe1000000u;
    ++cmdList;
}
