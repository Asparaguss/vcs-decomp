// Inferred accessor for complete US routine at 0x0883099c.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
void setFlag_0883099c(Word* record, Byte value) { record[18]=(record[18] & ~0x8000u) | ((value & 1) << 15); }
}
