typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Obj { char pad[80]; void* field80; };
extern "C" void* get_9ab08(void*);
extern "C" U get_165194(void*, U);
extern "C" U get_16518c(void*);
extern "C" U member_08905074(Obj* self, U arg)
{
    void* p = get_9ab08(self->field80);
    U a = get_165194(p, arg);
    U b = get_16518c(p);
    return b + (a << 6);
}
