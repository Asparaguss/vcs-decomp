extern "C" void lock_2a7be0();
extern "C" int readFlag_360618();
extern "C" void unlock_2a7c04();
extern "C" int testBit_880a5e0(int unused, int bit)
{
    lock_2a7be0();
    int v = readFlag_360618();
    int r = v & (1 << bit);
    int res = (r == 0);
    unlock_2a7c04();
    return res;
}
