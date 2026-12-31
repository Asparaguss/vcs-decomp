extern int g_blob_f024[3];
extern "C" void fn_2656f8(void*);
struct S_f024 { char pad0[72]; int f72; char pad1[16]; int* f92; };
extern "C" S_f024* f_887f024(S_f024* self) {
    fn_2656f8(self);
    self->f92 = g_blob_f024;
    self->f72 = (self->f72 & ~0xe) | 0xa;
    return self;
}
