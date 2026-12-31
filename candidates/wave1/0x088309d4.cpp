// Inferred accessor for complete US routine at 0x088309d4.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
void setFlag_088309d4(Word* record, Byte value) { record[18]=(record[18] & ~0x20000u) | ((value & 1) << 17); }
}
