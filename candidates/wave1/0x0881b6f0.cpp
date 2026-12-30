struct Target { char pad[2]; char flag; };
extern "C" {
void resetOwner(void* self);
Target* lookupTarget(void* value);
void clearTargets(void* self)
{
    resetOwner(self);
    Target* p = lookupTarget(*reinterpret_cast<void**>(reinterpret_cast<char*>(self)+0xc4));
    if (p) p->flag = 0;
    p = lookupTarget(*reinterpret_cast<void**>(reinterpret_cast<char*>(self)+0xb8));
    if (p) p->flag = 0;
    p = lookupTarget(*reinterpret_cast<void**>(reinterpret_cast<char*>(self)+0xcc));
    if (p) p->flag = 0;
    p = lookupTarget(*reinterpret_cast<void**>(reinterpret_cast<char*>(self)+0xc0));
    if (p) p->flag = 0;
}
}
