extern "C" unsigned randWord_08830a98();
typedef long long Wide_08830a98 __attribute__((mode(SI)));

extern "C" Wide_08830a98 interp_08830a98(int a0, int a1)
{
    return a0 + (((long long)randWord_08830a98() * (long long)(a1 - a0)) >> 31);
}
