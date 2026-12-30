struct S { char pad[0x27c]; unsigned word; };
extern "C" int testMask_08830dc4(S* p, unsigned mask) {
    return (p->word & mask) != 0;
}
