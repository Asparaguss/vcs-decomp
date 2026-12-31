struct S { char pad[24]; void* p; };
extern "C" {
void* call_6934c(void*);
void* func_0884d5d4(S* self){
    void** p = (void**)self->p;
    if(call_6934c(self)==0) return 0;
    if(*p) return *p;
    return 0;
}
}
