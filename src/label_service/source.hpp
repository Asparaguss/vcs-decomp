#pragma once
#include "file.hpp"
namespace clean_labels {
struct MemorySource {Byte* data; U bytes;};
struct Source {
    int type;
    U flags,reserved;
    union {Stream* file; U position;};
    U length;
    Byte* data;
    U last;
};
typedef char validSource[sizeof(Source)==28 && sizeof(MemorySource)==8?1:-1];
}
