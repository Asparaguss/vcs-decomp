typedef unsigned U;
typedef unsigned char Byte;
extern "C" void initializeBase_08a82198(void*);
extern const U vtable_08ba4b78[];

extern "C" void* construct_08826b7c(void* self){
    initializeBase_08a82198(self);
    reinterpret_cast<const U**>(self)[23]=vtable_08ba4b78;
    reinterpret_cast<U*>(self)[95]=8;
    return self;
}
