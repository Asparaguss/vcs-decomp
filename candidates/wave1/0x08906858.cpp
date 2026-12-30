typedef unsigned char Byte;

struct Record_08906858 { Byte base[0xe4]; int pending; };

extern "C" {
extern void* manager_08b1b198;
int classify_0363368(void*, void*);
void* current_015c424();
int validate_08906858(Record_08906858* record) {
    int kind = classify_0363368(manager_08b1b198, record) >> 8;
    if (kind < 0 || kind >= 70) return 0;
    if (!record->pending && record != current_015c424()) return 0;
    return 1;
}
}
