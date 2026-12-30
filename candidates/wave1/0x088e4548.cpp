extern "C" int callTarget_088e4548(void*);
struct Layout_088e4548 { char pad0[2120]; unsigned field2120; char pad1[104]; unsigned field2228; };
extern "C" int test_088e4548(Layout_088e4548* self) {
    int result = self->field2120 == 0;
    if (!callTarget_088e4548(self) && self->field2228 != 0x37) result = 0;
    return result;
}
