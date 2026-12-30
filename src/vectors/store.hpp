#ifndef VCS_US_WORD_STORE_HPP
#define VCS_US_WORD_STORE_HPP
#include "../memory/allocator.hpp"
#include "kind.hpp"
namespace clean_heap {
extern "C" void* allocateBytes(U);
extern "C" void releaseBytes(Byte*);
}
namespace clean_buckets {
extern "C" void* retryAllocation(clean_heap::U);
}
namespace clean_vectors {
using namespace clean_heap;
using clean_buckets::retryAllocation;
// All three callers index words. Their element types remain unidentified.
struct Store {
    U *first,*end,*limit;
    U capacity() const { return limit-first; }
    U size() const { return end-first; }
};
extern "C" void* moveStorage(void*,const void*,U);

}
#endif
