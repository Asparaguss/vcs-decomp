// 0x0883014c - initialises a small record: zeroes three words, then
// copies a fixed 0x27-byte block into the tail. Returns the record.
typedef unsigned Word;
struct Record_0883014c { Word pad0, pad1; Word f2, f3, f4; };
extern "C" {
void* sub_08b58ba0(void* dst, const void* src, unsigned count);
extern const char g_block_08b6ec5c[];
Record_0883014c* func_0883014c(Record_0883014c* p)
{
    p->f2 = 0;
    p->f3 = 0;
    p->f4 = 0;
    sub_08b58ba0(reinterpret_cast<char*>(p) + 20, g_block_08b6ec5c, 0x27);
    return p;
}
}
