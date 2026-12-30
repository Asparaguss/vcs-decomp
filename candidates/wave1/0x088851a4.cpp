typedef unsigned U;
struct Holder { char pad[16]; void* f16; };
extern "C" void release_0886766c(void*);
void releaseHolderA(Holder* self){
    release_0886766c(self->f16);
    self->f16=0;
}
