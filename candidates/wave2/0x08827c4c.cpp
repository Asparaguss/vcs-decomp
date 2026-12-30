typedef unsigned U;
typedef signed char SB;
struct Obj { char pad0[72]; U f48; char pad1[0x1e2-0x4c]; SB b1e2; };
extern "C" void call_04857c(U, void*, U);
void f_08827c4c(Obj* self, float x){
    if((unsigned char)((self->f48 & 0x200) != 0)){
        if(x > 50.0f){
            if(!(unsigned char)((self->b1e2 & 0x10) != 0)){
                call_04857c(0x4f, (char*)self + 48, 0);
            int v = self->b1e2;
            v &= ~0x10;
            v |= 0x10;
            self->b1e2 = (SB)v;
            }
        }
    }
}
