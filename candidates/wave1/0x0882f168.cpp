// 0x0882f168 - conditional cleanup/notify routine.
typedef unsigned char Byte;
typedef unsigned Word;
extern "C" {
Byte readByte_0882e9b4(const Byte* record);
void writeWord_0882e9d8(Word* record, Word value);
void sub_0882dfd0(Byte* p, Word value);
void sub_0882dc20(Byte* p);
void func_0882f210(Byte* p, Word value);

void func_0882f168(Byte* p)
{
    if (p[42]) {
        if (readByte_0882e9b4(p)) {
            if (p[43]) {
                sub_0882dfd0(p, 0);
                writeWord_0882e9d8(reinterpret_cast<Word*>(p), 1);
            } else {
                p[42] = 0;
                sub_0882dfd0(p, 0);
                sub_0882dc20(p);
            }
        }
    }
    if (p[44]) {
        if (readByte_0882e9b4(p)) {
            func_0882f210(p, 0);
        }
        p[44] = 0;
    }
}
}
