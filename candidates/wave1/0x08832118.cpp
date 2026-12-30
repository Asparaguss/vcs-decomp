struct S { unsigned char pad0[86]; short kind; unsigned char pad1[556-88]; signed char a; signed char b; };
extern "C" int f_8832118(S* self) {
    short v = self->kind;
    if (v == 0xfe || (v == 0x10a && self->a && self->b) || (v == 0xce && self->a && self->b))
        return 1;
    return 0;
}
