struct Item { char pad[72]; unsigned flags; char rest[4]; };
extern "C" { extern Item* gArray[52]; }
extern "C" void f(){
    unsigned short i = 0;
    for (; i < 52; i++) {
        Item* p = gArray[i];
        if (p) { p->flags |= 0x80000; gArray[i] = 0; }
    }
}
