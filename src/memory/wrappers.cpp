#include "allocator.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
void releaseImage(Heap*,Byte*);

// 08abe278 through 08abe32b. The distinct entry points share two bodies.
void* reserveObject(U bytes)
{
    return allocateImage(&mainHeap,bytes);
}
void* reserveArray(U bytes)
{
    return allocateImage(&mainHeap,bytes);
}
void freeObject(Byte* object)
{
    releaseImage(&mainHeap,object);
}
void freeArray(Byte* array)
{
    releaseImage(&mainHeap,array);
}
void* allocateBytes(U bytes)
{
    return allocateImage(&mainHeap,bytes);
}
// 08abe32c. Native 32-bit multiplication determines the zeroed byte count.
void* allocateCleared(U count,U stride)
{
    U bytes=count*stride;
    void* memory=allocateBytes(bytes);
    if(memory)fillBytes(memory,0,bytes);
    return memory;
}
void* allocateClearedFor(void*,U count,U stride)
{
    return allocateCleared(count,stride);
}
void releaseBytes(Byte* memory)
{
    releaseImage(&mainHeap,memory);
}

}
}
