struct S { char pad[0x265]; char flags; };
extern "C" int hasBit5_08830de4(S* p) {
    return (p->flags & 0x20) != 0;
}
