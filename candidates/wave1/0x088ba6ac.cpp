struct S { char pad[12]; void* field; };
extern "C" void release_0031d3bc(void*);
extern "C" int dispose_088ba6ac(S* self){
    void* p=self->field;
    if(p){ release_0031d3bc(p); self->field=0; return 1; }
    return 0;
}
