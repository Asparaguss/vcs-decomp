typedef unsigned U;
typedef unsigned char Byte;
struct VtEntry_08ba4838 {
    short offset;
    short pad;
    void (*fn)(void*, short);
};
struct Vt_08ba4838 {
    U pad[14];
    VtEntry_08ba4838 entry;
};
struct Record_08804c20 {
    Byte prefix[80];
    U* field80;
    short pad84;
    short field86;
    Byte pad88[2];
    unsigned char bit0 : 3;
    unsigned char bit1 : 5;
    Byte pad91;
    const Vt_08ba4838* vt;
};
extern "C" {
extern const Vt_08ba4838 vtable_08ba4838;
void initializeBase_08aaffd4(void*);
void attachField_08acfe30(void*, U*);
void finalizeSource_08acff50(void*);
Record_08804c20* copyRecord_08804c20(Record_08804c20* self, Record_08804c20* src) {
    initializeBase_08aaffd4(self);
    self->vt = &vtable_08ba4838;
    const VtEntry_08ba4838* e = &vtable_08ba4838.entry;
    e->fn(reinterpret_cast<char*>(self) + e->offset, src->field86);
    if (src->field80) attachField_08acfe30(self, src->field80);
    finalizeSource_08acff50(src);
    self->bit0 = src->bit0;
    self->bit1 = src->bit1;
    return self;
}
}
