#include "../memory/allocator.hpp"
namespace clean_resource_owner {
using clean_heap::Byte;
struct CountedRows {
    Byte* elements;
    int count;
};
extern "C" {
void freeArray(Byte*);
void freeObject(Byte*);
void releaseCountedRows(CountedRows* self,unsigned mode) {
    if(self) {
        freeArray(self->elements);
        self->count=0;
        if(mode&1)freeObject(reinterpret_cast<Byte*>(self));
    }
}
}
}
