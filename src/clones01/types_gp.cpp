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
U typeKey_0888e51c();
U typeKey_088b8950();
U typeKey_089041ac();
U typeKey_08965360();
U typeKey_08971ec8();
U typeKey_0897b4b0();
U typeKey_08980688();
U typeKey_089b9cc8();
U typeKey_089d273c();
U typeKey_089e7f48();
U typeKey_08a7faa4();
U typeKey_08a9a6cc();
U typeKey_08ac5950();
U typeKey_08b1e630();
U typeKey_08b1f874();
U typeKey_08b3ed98();
U typeKey_08b4fecc();

Byte acceptsType_088b8978(void*,U key){
    return typeKey_088b8950()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_089041d4(void*,U key){
    return typeKey_089041ac()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_08965388(void*,U key){
    return typeKey_08965360()==key || Byte(typeKey_089e7f48()==key || Byte(typeKey_08a9a6cc()==key));
}

Byte acceptsType_08971ef0(void*,U key){
    return typeKey_08971ec8()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_0897b4d8(void*,U key){
    return typeKey_0897b4b0()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_089b9cf0(void*,U key){
    return typeKey_089b9cc8()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_089d2764(void*,U key){
    return typeKey_089d273c()==key || Byte(typeKey_0888e51c()==key || Byte(typeKey_08a9a6cc()==key));
}

Byte acceptsType_08a7facc(void*,U key){
    return typeKey_08a7faa4()==key || Byte(typeKey_0888e51c()==key || Byte(typeKey_08a9a6cc()==key));
}

Byte acceptsType_08b1e658(void*,U key){
    return typeKey_08b1e630()==key || Byte(typeKey_089e7f48()==key || Byte(typeKey_08a9a6cc()==key));
}

Byte acceptsType_08b1f89c(void*,U key){
    return typeKey_08b1f874()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_08b3edc0(void*,U key){
    return typeKey_08b3ed98()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}

Byte acceptsType_08b4fef4(void*,U key){
    return typeKey_08b4fecc()==key || Byte(typeKey_08ac5950()==key || Byte(typeKey_08980688()==key));
}
}
