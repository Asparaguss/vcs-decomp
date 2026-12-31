typedef unsigned char Byte;

struct Record_08906dc4 {
    Byte base[2256];
    float scale;
};

extern "C" {
void applyScale_0102cd8(void*, float);
void applyField_08906dc4(Record_08906dc4* source, void* target) {
    applyScale_0102cd8(target, source->scale);
}
}
