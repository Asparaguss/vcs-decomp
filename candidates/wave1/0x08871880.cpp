typedef unsigned char u8;
typedef unsigned short u16;
struct A { int pad0, pad1, pad2; u8* arr; u8 count; };
struct B { int pad0, pad1, pad2; u8 key; };
extern "C" int f_8871880(A* a, B* b)
{
    u8 n = a->count;
    int i = 0;
    u8* p = 0; u8 k = 0;
    if (i < n) {
        p = a->arr;
        k = b->key;
        do {
            if (*(u16*)p == k) return i;
            i++; p += 8;
        } while (i < n);
    }
    return 0xff;
}
