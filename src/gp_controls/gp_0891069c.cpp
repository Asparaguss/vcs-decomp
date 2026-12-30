typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
namespace short_gp_views {
struct ObjectPair {
    B pad0[0x404];
    const void* owner;
    const void* target;
};
typedef char SizeObjectPair[sizeof(ObjectPair)==0x40c ? 1 : -1];
}
using short_gp_views::ObjectPair;
extern "C" {
extern B D_08bb2dc7;
}
extern "C" int leaf_0891069c(const ObjectPair* p0, const void* p1)
{
    if (D_08bb2dc7)
        return 0;
    if (!p0->target || p0->target == p1 || p0->target == p0->owner)
        return 1;
    return 0;
}
