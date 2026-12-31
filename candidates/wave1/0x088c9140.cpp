// Records a channel index and a base+offset address on a global object.
extern "C" {
extern unsigned char* g_088c9140_base;
void func_088c9140(unsigned* self, unsigned char index, unsigned offset)
{
    if (((unsigned char*)self)[0] && index < 4) {
        ((unsigned char*)self)[21529] = index;
        self[5383] = (unsigned)g_088c9140_base + offset;
    }
}
}
