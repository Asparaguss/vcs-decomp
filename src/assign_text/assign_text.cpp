#include "../text/types.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
void releaseImage(Heap*,Byte*);
U allocationSize(Heap*,Byte*);
void* copyImage(void*,const void*,U);
// The same external routine as trimImage at 08abe6bc.
void* reallocateImage(Heap*,void*,U,int);
}
}
namespace clean_text {
using namespace clean_heap;
extern "C" char emptyText;

static inline char* readText(const Text* out){return out->data;}
static inline void ensure(Text* out,U length)
{
    Heap* heap=&mainHeap;
    char* storage=out->data;
    char* empty=&emptyText;
    U required=length+1;
    if(storage!=empty){
        if(allocationSize(heap,reinterpret_cast<Byte*>(readText(out)))<required)
            out->data=static_cast<char*>(reallocateImage(heap,out->data,(length+32)&~31u,1));
    }else{
        out->data=static_cast<char*>(allocateImage(heap,(required+32)&~31u));
        *out->data=0;
    }
}

extern "C" void assignText(Text* out,const char* data,U length)
{
    if(length){
        ensure(out,length);
        copyImage(out->data,data,length+1);
        out->count=length;
    }else if(out->data!=&emptyText){
        releaseImage(&mainHeap,reinterpret_cast<Byte*>(out->data));
        out->data=&emptyText;
        out->count=0;
    }
}
}

