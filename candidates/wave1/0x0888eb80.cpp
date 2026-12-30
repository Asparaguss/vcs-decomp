extern "C" {
extern void sub_08a9b9a4(void*, void*, unsigned);
struct Child { char pad[72]; unsigned flags; };
struct Owner { char pad[112]; Child* child; };
void clearFlag_0888eb80(Owner* p)
{
    Child* c = p->child;
    unsigned f = c->flags & ~0x200u;
    c->flags = f;
    sub_08a9b9a4(p, c, f);
}
}
