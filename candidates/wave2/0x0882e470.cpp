typedef unsigned U;
typedef unsigned char Byte;
struct Ptr { static U at(U* p,int i){ return p[i]; } };
struct Obj { U* f0; U* f4; U* f8; U pad[4]; signed char s28; Byte b29; Byte b30; };
struct Obj2 { U* f0; U* f4; U* f8; U pad[4]; signed char s28; Byte b29; Byte b30; };
extern "C" void call_02de228(U);
void f(Obj* self){ if(self->b30) { call_02de228((U)self->f0); return; } else { Obj2* s2=(Obj2*)self; unsigned char n=s2->f8-s2->f4; if(n>0) { signed char idx=self->s28; if(idx>=0) { if((U)(self->f8 - self->f4) >= (U)idx && Ptr::at(self->f4,idx)!=0) call_02de228(Ptr::at(self->f4,idx)); } } } }
