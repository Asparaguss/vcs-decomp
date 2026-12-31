struct S_887d334 { char pad0[16]; };
extern "C" void fn_7921c(void*);
extern "C" S_887d334* f_887d334(S_887d334* self) {
    *(char*)self = 0;
    fn_7921c((char*)self + 16);
    return self;
}
