typedef unsigned int U;
typedef unsigned char B;

struct Record_0893b800 {
    U key;
    int first;
    int last;
};
struct Proto_0893b800 {
    B prefix[0x18];
    Record_0893b800* records;
};
struct Head_0893b800 {
    Proto_0893b800* proto;
    B toCount[0x34 - 4];
    int count;
};

extern "C" U leaf_0893b800(B* p0, U p1)
{
    int i = ((const Head_0893b800*)p0)->count - 1;
    if (i >= 0) {
        const Record_0893b800* records = ((const Head_0893b800*)p0)->proto->records;
        U cursor = (U)p0 + i * 4;
        do {
            const U index = *(const U*)&((const B*)cursor)[0x2b8];
            if (p1 == records[index].key)
                return (U)i;
            --i;
            cursor -= 4;
        } while (i >= 0);
    }
    return (U)-1;
}
