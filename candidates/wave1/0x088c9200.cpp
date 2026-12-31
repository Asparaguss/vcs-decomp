extern "C" {
extern void* g_088c9200;
void* sub_0883c1c68(unsigned);
void func_088c9200(unsigned a0, unsigned a1, unsigned a2)
{
    void* r = sub_0883c1c68((unsigned)g_088c9200);
    *(unsigned*)((char*)r + 2280) = a2;
}
}
