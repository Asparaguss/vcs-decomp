#pragma once
namespace clean_arrays {
typedef unsigned U;
typedef unsigned char Byte;
typedef void (*Step)(void*,const void*);
typedef void* (*Construct)(void*);
typedef void (*Destruct)(void*,U);
typedef void* (*Reserve)(U);
typedef void (*Release)(void*);
typedef void (*ReleaseWithSize)(void*,U);
struct ArrayProgress {
    Byte* first;
    int count;
    U stride;
    int done,constructing;
    int release;
    Destruct destructor;
    Release freeData;
    int hasSize;
};
struct ArrayScope {
    ArrayScope* previous;
    Byte kind,pad[3];
    ArrayProgress* progress;
    Byte other[100];
};
typedef char validArrayScope[sizeof(ArrayProgress)==36 && sizeof(ArrayScope)==112 ? 1 : -1];
}
