#include "../memory/allocator.hpp"
namespace clean_resource_owner {
using clean_heap::Byte;
struct ScratchBuffer {
    Byte* elements;
};
extern "C" {
void freeArray(Byte*);
void freeObject(Byte*);
void releaseScratchBuffer(ScratchBuffer* self,unsigned mode) {
    if(self) {
        freeArray(self->elements);
        if(mode&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
