// Inferred accessor for complete US routine at 0x08830968.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
void setFlag_08830968(Word* record, Byte value) { record[18]=(record[18] & ~0x4000u) | ((value & 1) << 14); }
}
