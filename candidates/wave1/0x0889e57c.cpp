typedef unsigned U;
struct Obj { U a, b; void* child[1]; };
extern "C" int CHK(void*);
extern "C" int checkChildren_0889e57c(Obj* self)
{
    for (int i = 0; i < 1; i++) if (!CHK(self->child[i])) return 0;
    return 1;
}
