#ifndef VCS_CLEAN_BUCKET_TYPES_HPP
#define VCS_CLEAN_BUCKET_TYPES_HPP
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void* allocateBytes(U);
extern "C" void releaseBytes(Byte*);
extern "C" void freeObject(Byte*);
}
namespace clean_buckets {
using namespace clean_heap;
struct Link { Link *next,*previous; };
struct List { Link* sentinel; };
struct Buffer { Byte *first,*end,*limit; };
struct Node { Node* next;U key; };
struct Bounds { Node** slots; };
struct Buckets { Node **first,**end; Bounds limit; U size() const { return end-first; } };
struct Set { U state;Buckets nodes;U count; };

struct Cursor { Node* node;Set* set; };
extern "C" void clearList(List*);
extern "C" void clearBuckets(Set*);
}
#endif
