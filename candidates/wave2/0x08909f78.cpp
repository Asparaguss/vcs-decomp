typedef unsigned int U;
typedef unsigned char Byte;
struct Obj { Byte pad0[456]; U f456; };
extern "C" U fn_08909f78(Obj* self) { return self->f456 & 1u; }
