typedef unsigned U;
typedef unsigned char Byte;
extern "C" {
extern const U vtable_0888fabc[];
extern void sub_08a66220(void*, U);
extern void sub_08abe2c0(void*);
extern void sub_08b65844();
extern void* volatile service_0888fabc;
extern void sub_0880e5bc(void*, signed char, unsigned short);
}
struct Target { char pad[3]; signed char c3; char pad2[4]; unsigned short u8; };
struct Record { Byte base[92]; const U* methods; Byte pad1[256]; Target* target; };
extern "C" void destroyDerived_0888fabc(Record* self, U flags)
{
    if(self){
        self->methods = vtable_0888fabc;
        if(!service_0888fabc) sub_08b65844();
        sub_0880e5bc(service_0888fabc, self->target->c3, self->target->u8);
        sub_08a66220(self, 0);
        if(flags & 1) sub_08abe2c0(self);
    }
}
