struct Entry { char pad0[16]; int field16; char pad1[6]; unsigned char used26; char pad2[5]; };
extern "C" {
extern Entry gTable[];
int getIndex();
}
extern "C" void f(){
    int idx = getIndex();
    if (idx == -1) return;
    gTable[idx].used26 = 0;
    gTable[idx].field16 = 0;
}
