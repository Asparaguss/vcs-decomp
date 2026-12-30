struct Obj { char pad[8]; signed char flags; };
extern "C" unsigned f_88b5bec(Obj* o) { return o->flags & 1; }
