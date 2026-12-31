extern "C" {
typedef unsigned char B;
struct Method { short adjust; short pad; void* (*call)(void*); };
struct IntMethod { short adjust; short pad; int (*call)(void*); };
struct Methods { char prefix[216]; Method entry; };
struct Other { char pad[36]; const IntMethod* methods; };
struct Record { char pad[44]; short flags; char rest[18]; };
struct Root { char pad[8]; Record* records; };
struct Entity {
    char pad0[92];
    const Methods* methods;
    char pad1[456 - 96];
    int flags1;
    int pad2;
    int flags2;
    char pad3[2228 - 468];
    int type;
};
extern Root* g_8908c50_table;
bool f(Entity* self)
{
    const Method* m;
    Other* obj;
    const IntMethod* om;
    int id;
    Record* rec;
    if (self->type == 0x2d || self->type == 0x2e || self->type == 0x30 ||
        (!(self->flags1 & 1) && !(B)(self->type == 0x3a || self->type == 0x39)) ||
        ((self->flags2 & 0x1000) && !(B)(self->type == 0x3a || self->type == 0x39)) ||
        (self->type == 0x11 &&
         (m = &self->methods->entry,
          obj = (Other*)m->call((char*)self + m->adjust),
          om = obj->methods + 1,
          id = om->call((char*)obj + om->adjust),
          rec = g_8908c50_table->records + id,
          ((((unsigned)rec->flags & 0xf000) >> 12) & 2) != 0)))
        return true;
    return false;
}
}
