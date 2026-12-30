#ifndef CLEAN_COST_QUEUE_HPP
#define CLEAN_COST_QUEUE_HPP
#include "../memory/allocator.hpp"
namespace clean_queue {
using namespace clean_heap;
typedef unsigned short Index;
struct Queue { Index head[10]; };
struct Entry { Index key,unknown; float cost,estimate; Index next,tail; };
typedef char QueueLayout[sizeof(Queue)==20 && sizeof(Entry)==16?1:-1];
}
#endif
