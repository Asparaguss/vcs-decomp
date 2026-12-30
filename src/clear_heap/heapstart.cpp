#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void clearRegion(Heap* h)
{
    h->root=0;
    h->first=0;
    h->terminal=0;
    h->top=0;
    h->returned=0;
}
extern "C" void spanMarker(Block*,U){}
}
