typedef unsigned char Byte;

struct Item28 { Byte data[28]; };
struct Record {
    Byte base[0x574];
    Item28 items[1];
    Byte pad[0x789 - 0x574 - 28];
    signed char index;
};

extern "C" Item28* getItem_08906534(Record* record) {
    return &record->items[record->index];
}
