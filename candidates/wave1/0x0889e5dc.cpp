typedef unsigned U;
struct Obj { U a, b; void* child[1]; };
extern "C" void CALL(void*);
extern "C" void clearChildren_0889e5dc(Obj* self)
{
    for (int i = 0; i < 1; i++) CALL(self->child[i]);
}
