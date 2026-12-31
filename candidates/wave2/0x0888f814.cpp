typedef unsigned U;
extern "C" {
U allocationMessage(const char*);
void abortRuntime();
extern char error_0888f814[7];
extern char global_0888f814[16];
}
struct Holder { char pad[100]; void* ptr; };
struct Inner { char pad[52]; unsigned short val; };
struct S { char pad[120]; U flags; };
U checkBit_0888f814(S* p, U idx)
{
    U val = ((Inner*)((Holder*)global_0888f814)->ptr)->val;
    if (idx == val)
        return 1;
    asm volatile("" ::: "memory");
    if (idx >= 8) {
        asm volatile("" ::: "memory");
        allocationMessage(error_0888f814);
        abortRuntime();
    }
    return (p->flags & (1u << (idx & 31))) != 0;
}
