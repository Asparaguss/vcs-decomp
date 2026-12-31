typedef unsigned char Byte;
typedef unsigned Word;
struct Item28 { Byte items[28]; };
struct Record { Byte base[0x574]; Item28 items[1]; Byte pad[0x789 - 0x574 - 28]; signed char index; };
extern "C" {
Word* lookup_031bd70(void*);
int testItem_08906704(Record* record) {
    Item28* item = &record->items[record->index];
    Word* value = lookup_031bd70(*(void**)((Byte*)item + 4));
    int t = (*value & 0x80) != 0;
    unsigned char f = t;
    if (f) return 1;
    return 0;
}
}
