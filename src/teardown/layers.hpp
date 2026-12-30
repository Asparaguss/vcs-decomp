#ifndef VCS_TEARDOWN_LAYERS_HPP
#define VCS_TEARDOWN_LAYERS_HPP
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void freeObject(Byte*);
}
namespace clean_teardown {
using namespace clean_heap;
struct Member { U prefix[27]; const U* methods; };
}
#endif
