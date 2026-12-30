// Replaces an owned pointer and ownership flag, releasing the old pointer and
// notifying the owning object.
struct S { unsigned char pad[64]; void* ptr; unsigned mid; unsigned flags; };

extern "C" void releaseOld_088306b0(void*);
extern "C" void refresh_088306b0(S*);

extern "C" void set_088306b0(S* s, void* ptr, unsigned char flag)
{
    if (s->ptr && (s->flags & 1))
        releaseOld_088306b0(s->ptr);
    s->ptr = ptr;
    s->flags = (s->flags & ~1u) | (flag & 1u);
    refresh_088306b0(s);
}
