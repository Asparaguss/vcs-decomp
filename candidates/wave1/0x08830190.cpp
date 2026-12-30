// 0x08830190 - resets a large record and three small globals. Returns the
// record pointer.
typedef unsigned Word;
typedef unsigned char Byte;
struct Record_08830190 { Byte data[216]; };
extern "C" {
void* sub_08b60c7c(void* p, Word a, Word b, const void* c);
extern const char g_const_0882c14c[];
extern Word g_a_08830190;
extern Word g_b_08830190;
extern Byte g_c_08830190;
Record_08830190* func_08830190(Record_08830190* p)
{
    sub_08b60c7c(reinterpret_cast<char*>(p) + 152, 2, 0x3c, g_const_0882c14c);
    *reinterpret_cast<Word*>(reinterpret_cast<char*>(p) + 0) = 0;
    *reinterpret_cast<Word*>(reinterpret_cast<char*>(p) + 148) = 0;
    *reinterpret_cast<Word*>(reinterpret_cast<char*>(p) + 152) = 0;
    *reinterpret_cast<Word*>(reinterpret_cast<char*>(p) + 212) = 1;
    *reinterpret_cast<Byte*>(reinterpret_cast<char*>(p) + 12) = 0;
    g_a_08830190 = 0;
    g_b_08830190 = 0x6d6;
    g_c_08830190 = 0;
    return p;
}
}
