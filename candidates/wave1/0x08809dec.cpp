typedef unsigned U;
extern "C" {
void deleteObject_08abe2c0(void*);
void deleteIfOwned(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}
}
