// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
U typeKey_0884e958();
U typeKey_08980688();
U typeKey_08ac5950();

Byte acceptsType_0884e980(void*,U key){
    return typeKey_0884e958()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}
}
