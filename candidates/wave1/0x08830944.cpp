// Inferred accessor for complete US routine at 0x08830944.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
void setFlag_08830944(Word* record, Byte value) { record[18]=(record[18] & ~0x1000u) | ((value & 1) << 12); }
}
