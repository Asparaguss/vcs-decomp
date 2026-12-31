// Clears an owned pointer and its ownership flag.
struct S { unsigned char pad[64]; void* ptr; unsigned mid; unsigned flags; };

extern "C" S* reset_08830694(S* s)
{
    s->ptr = 0;
    s->flags &= ~1u;
    return s;
}
