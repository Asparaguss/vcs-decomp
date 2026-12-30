#include "../stream_index/index.hpp"
namespace clean_index {
// A byte prefix comparison for PSP device names. It includes embedded zeroes.
extern "C" int comparePathPrefix(const char* left,const char* right,U count){
    const Byte* a=reinterpret_cast<const Byte*>(left);
    const Byte* b=reinterpret_cast<const Byte*>(right);
    while(count--){
        if(*a!=*b)return *a-*b;
        ++a;
        ++b;
    }
    return 0;
}
}
