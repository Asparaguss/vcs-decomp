typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
extern "C" {
void remove_08891b8c(void*, U);
void fn_08a660dc(void*);
void finishBase_08a9a87c(void*, U);
void deleteObject_08abe2c0(void*);
extern const U vtable_08ba5418[];
}
struct Member;
struct Self {
    Byte pad[108];
    const U* methods;
    Member* member;
};
struct Member {
    Byte pad[92];
    Byte* methods;
};
struct Slot {
    short offset;
    Byte pad[2];
    void (*dispatch)(void*, U);
};
void finishBase_0888e5e4(Self* self, U flags)
{
    if (!self) return;
    self->methods = vtable_08ba5418;
    remove_08891b8c(self->member, 1);
    fn_08a660dc(self->member);
    if (self->member) {
        Slot* slot = (Slot*)(self->member->methods + 24);
        slot->dispatch((Byte*)self->member + slot->offset, 3);
    }
    asm volatile("" ::: "memory");
    finishBase_08a9a87c(self, 0);
    if (flags & 1)
        deleteObject_08abe2c0(self);
}
