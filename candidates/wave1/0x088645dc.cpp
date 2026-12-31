struct Entry { char pad[24]; unsigned short count; char rest[6]; };
extern "C" { extern Entry gTable[]; }
extern "C" int f(int x){
    int idx = x & 0xffff;
    if (x == -1) return -1;
    int hi = (x & 0xffff0000) >> 16;
    if (hi == gTable[idx].count) return idx;
    return -1;
}
