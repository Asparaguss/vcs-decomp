#pragma once
#include "../script/labels.hpp"
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void* reserveArray(U);
extern "C" void freeArray(Byte*);
}
namespace clean_labels {
using namespace clean_heap;
struct Key {
    Half* text;
    char name[8];
};
struct Index {Key* entries; U count;};
struct Strings {Half* data; U count;};
struct Bank {Index index;Strings strings;};
struct Location {char name[8];U offset;};
struct Locations {Location rows[200];Half count;};
struct Language {U state,code;};
struct Stream;
}
struct LabelService {
    clean_labels::Bank primary,secondary;
    clean_heap::Byte language,allowSecondary,loaded;
    char bankName[8];
    clean_labels::Locations locations;
    clean_heap::Byte active;
};
namespace clean_labels {
typedef char validLayout[sizeof(LabelService)==0x994 && sizeof(Key)==12 && sizeof(Location)==12 && sizeof(Locations)==0x964?1:-1];
extern "C" {
int readLabelBytes(Stream*,void*,U);
const Half* lookupLabel(Index*,const char*,bool*);
void readLabelLocations(Locations*,U,Stream*,U*,U);
}
}
