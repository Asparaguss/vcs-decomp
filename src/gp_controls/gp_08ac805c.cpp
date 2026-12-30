typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
namespace short_gp_views {
struct SignedPair {
    B pad0[0x474];
    short first;
    B pad1[0x4];
    short second;
};
typedef char SizeSignedPair[sizeof(SignedPair)==0x47c ? 1 : -1];
}
using short_gp_views::SignedPair;
extern "C" {
extern B D_08bb2dc7;
}
extern "C" int leaf_08ac805c(const SignedPair* p0, short p1, short p2)
{
    if (D_08bb2dc7)
        return 0;
    if (p0->first == p1 && p0->second == p2)
        return 1;
    return 0;
}
