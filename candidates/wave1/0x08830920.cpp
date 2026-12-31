// Inferred accessor for complete US routine at 0x08830920.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
Word hasFlag_08830920(const Word* record) { return (record[19] & 0x100000)!=0; }
}
