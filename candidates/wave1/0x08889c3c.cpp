extern "C" {
void call_0364290();
int call_0b1bec(void*);
unsigned call_0b293c(void*);
}
extern void* gp_ptr_5896;
extern char sym_09cf50[];
extern "C" int f_08889c3c(void* p0, void* a1, void* a2)
{
    if (!gp_ptr_5896)
        call_0364290();
    if (call_0b1bec(gp_ptr_5896)) {
        if (a2 != (void*)sym_09cf50)
            return 1;
        if (!gp_ptr_5896)
            call_0364290();
        return call_0b293c(gp_ptr_5896) == *(unsigned*)((char*)p0 + 20);
    }
    return a1 == a2;
}
