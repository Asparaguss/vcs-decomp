// Sets a flag byte in a global byte table, for both channel groups.
extern "C" {
extern unsigned char g_088c918c_flags[4];
void func_088c918c(unsigned p0, unsigned index)
{
    g_088c918c_flags[index] = 1;
}
}
