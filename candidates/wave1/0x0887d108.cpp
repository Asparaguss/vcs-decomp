struct S_887d108 { char pad0[384]; unsigned f384; char pad1[0]; };
extern "C" void fn_79228(void*, void*, void*);
extern "C" void f_887d108(S_887d108* self) {
    unsigned f = self->f384;
    if (!(f & 2)) {
        self->f384 = f | 2;
        fn_79228((char*)self + 304, (char*)self + 16, (char*)self + 64);
    }
}
