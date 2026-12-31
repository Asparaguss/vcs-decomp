// Inferred accessor for complete US routine at 0x088309fc.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
void setFlag_088309fc(Word* record, Byte value) { record[19]=(record[19] & ~2u) | ((value & 1) << 1); }
}
