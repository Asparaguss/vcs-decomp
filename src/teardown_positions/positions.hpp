#ifndef VCS_TEARDOWN_POSITIONS_HPP
#define VCS_TEARDOWN_POSITIONS_HPP
#include "../memory/allocator.hpp"

namespace clean_heap {
extern "C" {
void releaseImage(Heap*,Byte*);
extern Heap positionHeap;
}
}

namespace clean_teardown {
using namespace clean_heap;
// Only the two-word base is required by the method-only forms.
struct Service { U prefix;const U* methods; };
typedef char serviceLayout[sizeof(Service)==8?1:-1];
struct MatrixOwner { U matrix[16];void* owned;U state,flags; };
struct Positioned { U prefix;const U* methods;U data[2];MatrixOwner transform; };
typedef char matrixLayout[sizeof(MatrixOwner)==76 && sizeof(Positioned)==92?1:-1];
extern "C" {
void releaseMatrix(void*);
extern const U vtable_08ba902c[];
extern const U vtable_08ba903c[];
extern const U vtable_08ba904c[];
extern const U vtable_08ba905c[];
extern const U vtable_08ba957c[];
extern const U vtable_08ba975c[];
extern const U vtable_08ba976c[];
extern const U vtable_08ba983c[];
extern const U vtable_08ba99b4[];
extern const U vtable_08ba9acc[];
extern const U vtable_08ba9b0c[];
extern const U vtable_08ba9c9c[];
}
}
#endif
