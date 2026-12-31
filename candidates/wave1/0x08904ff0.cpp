typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Obj { char pad[80]; void* field80; };
struct Slot { char pad[20]; U field20; };
extern "C" void* get_9ab08(void*);
extern "C" U get_165194(void*, U);
extern "C" U get_16518c(void*);
extern "C" void get_5d9ac(U, U, U, U);
extern "C" U apply_08904ff0(Obj* self, U arg1, U arg2)
{
    void* p = get_9ab08(self->field80);
    Slot* q = *(Slot**)((char*)self + 700 + arg2 * 4);
    U a = get_165194(p, q->field20);
    U b = get_16518c(p);
    U idx = b + (a << 6);
    get_5d9ac(arg1, arg1, 1, idx);
    return arg1;
}
