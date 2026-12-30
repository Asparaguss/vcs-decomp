#include "types.hpp"
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
void* copyImage(void*,const void*,U);
}
}
namespace clean_text {
using namespace clean_heap;
static inline U textCapacity(U required){return (required+32)&~31u;}
extern "C" {
extern char emptyText;

void initText(Text* out,const char* data,U length)
{
    out->count=length;
    if(length==0){
        out->data=&emptyText;
        return;
    }
    out->data=static_cast<char*>(allocateImage(&mainHeap,textCapacity(length+1)));
    copyImage(out->data,data,out->count);
    out->data[out->count]=0;
}

}
}
