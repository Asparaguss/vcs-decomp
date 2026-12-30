struct S { char pad[16]; };
extern "C" {
void fn_0886189c(void*,void*,int,void*);
extern int value_08a00000[4];
extern float float_08a00004;
}
int copyFloat_08885dc8(S* self){
    fn_0886189c(self,(char*)self+16,1,&value_08a00000[0]);
    float_08a00004=(float)value_08a00000[0];
    return 0;
}
