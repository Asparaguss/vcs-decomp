#include "../memory/allocator.hpp"
namespace clean_channels {
using clean_heap::U;
using clean_heap::Byte;
struct History;
extern "C" {
U typeKey_089e7f48();
U typeKey_08a9a6cc();
Byte acceptsHistoryType(History*,U key)
{
    return typeKey_089e7f48()==key || Byte(typeKey_08a9a6cc()==key);
}
}
}
