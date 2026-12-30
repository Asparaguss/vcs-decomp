struct Item { char bytes[16]; };
struct S { char pad[0x60]; Item items[1]; };
extern "C" Item* index_08830db4(S* p, int i) {
    return &p->items[i];
}
