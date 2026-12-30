typedef unsigned int U;
typedef unsigned char B;

struct Owner_089990e0 {
    B prefix[0x70];
    B* subject;
};
struct TypeFlags_089990e0 {
    B prefix[0x48];
    U flags;
};
struct ActorSelection_089990e0 {
    TypeFlags_089990e0 header;
    B toSelected[0x789 - 0x4c];
    signed char selected;
};

extern "C" U leaf_089990e0(B* p0)
{
    p0 = ((Owner_089990e0*)p0)->subject;
    if (p0 && (B)((((const TypeFlags_089990e0*)p0)->flags & 14) == 6)) {
        int selected = ((const ActorSelection_089990e0*)p0)->selected;
        B* entry = p0 + (selected * 28 + 0x574);
        return entry[0x18];
    }
    return 0;
}
