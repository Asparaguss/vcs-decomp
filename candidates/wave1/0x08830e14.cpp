struct S { char pad[0x384]; int word; };
extern "C" int getWord384_08830e14(S* p) {
    return p->word;
}
