// Marks an entry with a state flag and resets a timestamp to the sentinel.
extern "C" void setState_0890562c(void* self, int value);
extern "C" void resetState_0890562c(void* self, void* entry)
{
    void* s = self;
    void* e = entry;
    setState_0890562c(e, 1);
    unsigned int flags = *(unsigned int*)((char*)e + 472);
    flags = (flags & ~0x700u) | 0x500u;
    *(unsigned int*)((char*)e + 472) = flags;
    *(float*)((char*)s + 36) = -1000.0f;
}
