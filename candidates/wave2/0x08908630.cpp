extern "C" {
int sub_10944c(void*);
int sub_1042a8(void*, void*);
void* sub_31bd70(void*);
void sub_103e38(void*, void*);
void sub_10416c(void*, int);

struct Slot_8908630 { char pad[4]; void* value; char rest[20]; };
struct Self_8908630 {
    char pad0[1396];
    Slot_8908630 slots[1];
    char pad1[1676 - 1396 - 28];
    int field1676;
    char pad2[1929 - 1680];
    signed char index;
};

void f_8908630(Self_8908630* self)
{
    Slot_8908630* s;
    if (!sub_10944c(self) || (s = &self->slots[self->index], sub_1042a8(self, s->value) != 5)) {
        Slot_8908630* t = &self->slots[self->index];
        void* obj = sub_31bd70(t->value);
        sub_103e38(self, *(void**)((char*)obj + 96));
    }
    int v = self->field1676;
    if (v != 0x30) {
        sub_10416c(self, v);
        self->field1676 = 0x30;
    }
}
}
