#include "types.hpp"
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
U allocationSize(Heap*,Byte*);
void* copyImage(void*,const void*,U);
}
}

namespace clean_text {
using namespace clean_heap;
static inline char* readText(const Text* text){return text->data;}
extern "C" {
extern char emptyText;
U stringBytes(const char*);

// 08b670d0. Reallocation rounds up the byte count including the terminator.
// First allocation advances one more byte before rounding.
void appendChars(Text* out,const char* data)
{
    U length=stringBytes(data);
    U n=out->count+length;
    Heap* heap=&mainHeap;
    char* storage=out->data;
    char* empty=&emptyText;
    U required=n+1;
    if(storage!=empty){
        if(allocationSize(heap,reinterpret_cast<Byte*>(readText(out)))<required)
            out->data=static_cast<char*>(trimImage(heap,out->data,(n+32)&~31u,1));
    }else{
        out->data=static_cast<char*>(allocateImage(heap,(required+32)&~31u));
        *out->data=0;
    }
    copyImage(out->data+out->count,data,length+1);
    out->count+=length;
}

// 08b680f4. Reload source fields after any allocation and count after copy.
void appendText(Text* out,const Text* in)
{
    U n=out->count+in->count;
    Heap* heap=&mainHeap;
    char* storage=out->data;
    char* empty=&emptyText;
    U required=n+1;
    if(storage!=empty){
        if(allocationSize(heap,reinterpret_cast<Byte*>(readText(out)))<required)
            out->data=static_cast<char*>(trimImage(heap,out->data,(n+32)&~31u,1));
    }else{
        out->data=static_cast<char*>(allocateImage(heap,(required+32)&~31u));
        *out->data=0;
    }
    copyImage(out->data+out->count,in->data,in->count+1);
    out->count+=in->count;
}
}
}

