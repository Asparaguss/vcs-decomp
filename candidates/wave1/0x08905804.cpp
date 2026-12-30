// Updates bit 0 of the flag word at offset 456 from the low bit of the value.
extern "C" void setFlag_08905804(void* self, unsigned char value)
{
    unsigned int flags = *(unsigned int*)((char*)self + 456);
    flags = (flags & ~1u) | ((unsigned int)value & 1u);
    *(unsigned int*)((char*)self + 456) = flags;
}
