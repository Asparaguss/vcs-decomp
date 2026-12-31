struct Entry {
    short offset;
    short pad;
    void (*fn)(void*);
};
struct Table {
    char pad0[24];
    Entry first;
    char pad1[56];
    Entry second;
};
struct S {
    char pad0[17];
    char flag;
    char pad1[6];
    short field24;
    char pad2[4];
    short field30;
    char pad3[4];
    Table* table;
};
extern "C" void initState(S*);
extern "C" void fn088df8a8(S* s)
{
    initState(s);
    Entry* first = &s->table->first;
    first->fn(reinterpret_cast<char*>(s) + first->offset);
    Entry* second = &s->table->second;
    second->fn(reinterpret_cast<char*>(s) + second->offset);
    s->field24 = -1;
    s->flag = 0;
    s->field30 = -1;
}
