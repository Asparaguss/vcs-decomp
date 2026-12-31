struct Obj { int field0; int field4; char pad[48]; int field56; };
extern "C" void initArray(void*, unsigned, unsigned, void (*)(void*));
extern "C" void initElem_08873418(void*);
extern "C" void sub_08b1b6d0(void*, void*, int);
extern "C" Obj* sub_08873418(Obj* self)
{
    initArray(&self->field4, 1, 0x34, initElem_08873418);
    char* p = (char*)self + 52;
    *(int*)(p - 48) = 0;
    self->field0 = (int)&self->field4;
    int tmp;
    sub_08b1b6d0(&tmp, &self->field56, 0);
    return self;
}
