#ifndef VCS_FRONT_STORAGE_HPP
#define VCS_FRONT_STORAGE_HPP
#include "../vectors/pointer_list.hpp"
namespace clean_front {
using namespace clean_heap;
using clean_vectors::PointerList;
struct Widget;
struct Front {Byte prefix[0x24];PointerList<Widget> widgets;Byte tail[8];};
typedef char validFront[sizeof(Front)==0x38 && sizeof(PointerList<Widget>)==12?1:-1];
}
#endif
