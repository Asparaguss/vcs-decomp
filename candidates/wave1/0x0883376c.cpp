// Candidate reconstruction for 0x0883376c.
// Refreshes/flag-updates a manager's nodes and walks its node list.
typedef unsigned char Byte;

struct Node_0883376c {
    Byte pad0[236];
    int flag236;              // +236
    Byte pad1[1252-240];
    float f1252;              // +1252
    Byte pad2[2196-1256];
    int i2196;                // +2196
};

struct Self_0883376c {
    Byte pad0[565];
    Byte count565;            // +565
    Byte pad1[618-566];
    signed char b618;         // +618
    Byte pad2[900-619];
    Node_0883376c* p900;      // +900
};

extern "C" {
extern Byte gp_byte7704;
extern float gp_float7676;
extern char gp_obj7696;
int sub_00010944c(Node_0883376c*);
void sub_000066fc(void*, int);
void sub_000e7674(void*, int, int, int, int, int, float);
Node_0883376c* sub_002faf7c(Self_0883376c*, int);

void func_0883376c(Self_0883376c* self){
    Node_0883376c* p=self->p900;
    if(p){
        int* q=(int*)((char*)p+236);
        *q|=0x04000000;
        if(self->p900->i2196!=0x10){
            if(sub_00010944c(self->p900)!=0 || (self->b618&2)==0){
                if(self->p900->f1252<30.0f){
                    int v=(short)(gp_byte7704-8);
                    if(v<0)v=0;
                    sub_000066fc(&gp_obj7696,v&0xff);
                }
                sub_000e7674(self->p900,0,0x2e,0,0,0,gp_float7676);
            }
        }
    }
    for(int i=0;i<self->count565;i++){
        if(sub_002faf7c(self,i)){
            if(sub_002faf7c(self,i)->i2196!=0x10){
                sub_002faf7c(self,i)->flag236|=0x04000000;
                if(sub_00010944c(sub_002faf7c(self,i))!=0 || (self->b618&2)==0){
                    sub_000e7674(sub_002faf7c(self,i),0,0x2e,0,0,0,gp_float7676);
                }
            }
        }
    }
}
}
