#ifndef VCS_TABLE_TYPES_HPP
#define VCS_TABLE_TYPES_HPP
#include "../memory/allocator.hpp"
namespace clean_table {
using namespace clean_heap;
union Tint {struct {Byte r,g,b,a;}; U packed;};
struct Attachment {U prefix,flags,unused,result;};
struct Owner { U prefix[20],references; };
struct Entry { Owner* owner;Tint tint;U references;Attachment* attachment; };
struct Table { Entry** elements; int count,capacity; };
typedef char entrySize[sizeof(Entry)==16?1:-1];
}
#endif
