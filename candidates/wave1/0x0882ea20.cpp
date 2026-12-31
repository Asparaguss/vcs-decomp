// 0x0882ea20 - sets a byte field and a word field to 1.
typedef unsigned Word;
typedef unsigned char Byte;
extern "C" {
void writeByte_0882ea18(Byte* record, Word value);
void writeWord_0882e9d8(Word* record, Word value);
void func_0882ea20(Byte* record)
{
    writeByte_0882ea18(record, 1);
    writeWord_0882e9d8(reinterpret_cast<Word*>(record), 1);
}
}
