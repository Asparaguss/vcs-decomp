#include "../vectors/kind.hpp"
// The compiler emits its own SNC virtual call sequence.
// Unobserved virtual slots and actual type names are provisional.
struct OwnedObject {
    unsigned tag;
    virtual ~OwnedObject();
};
extern "C" {


clean_vectors::Kind zeroByte_08821bd8(){
    const clean_vectors::Kind& k=clean_vectors::Kind();
    return k;
}
}
