typedef unsigned U; typedef unsigned char Byte;
struct O { Byte base[92]; const U* volatile methods; Byte tail[284]; int flag; void* first; void* second; };
extern "C" {
void* operatorDelete_02ba2c0(void*);
void baseDtor_027e23c(void*,int);
extern const U vtable_08ba5180[];

void destroy_0886c540(O* self,int flags){
    if(self){
        self->methods=vtable_08ba5180;
        operatorDelete_02ba2c0(self->first);
        operatorDelete_02ba2c0(self->second);
        baseDtor_027e23c(self,0);
        if(flags&1)operatorDelete_02ba2c0(self);
    }
}
}
