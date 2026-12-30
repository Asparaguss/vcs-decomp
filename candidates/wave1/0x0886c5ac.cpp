// US VCS. Reconstruction candidate for 0x886c5ac.
typedef unsigned char Byte;
struct Obj_0886c5ac {
    Byte base[384];
    void* first;
    void* second;
};
extern "C" {
void dispose_0207dac(void*);
void baseDtor_027e3a0(void*);
void destroy_0886c5ac(Obj_0886c5ac* self){
    dispose_0207dac(self->first);
    dispose_0207dac(self->second);
    baseDtor_027e3a0(self);
}
}
