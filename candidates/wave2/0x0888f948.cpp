typedef unsigned U;
extern "C" {
U allocationMessage(const char*);
void abortRuntime();
extern char error_0888f948[7];
}
struct S { char pad[120]; U flags; };
void f(S* p, U idx)
{
    if (idx >= 8) {
        asm volatile("" ::: "memory");
        allocationMessage(error_0888f948);
        abortRuntime();
    }
    U& flags = p->flags;
    flags |= 1u << (idx & 31);
}
