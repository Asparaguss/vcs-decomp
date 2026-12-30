typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
float leaf_088933e8(float,float);
void applyAction_08ace418(U*,int,float*,float,float);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
extern "C" int applyAction_0880885c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,5,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    float* params=reinterpret_cast<float*>(scriptParameters_08bc7408);
    float p1=params[1], p2=params[2], p3=params[3], p4=params[4];
    float lo1=p1, hi1=p3;
    float lo2=p2, hi2=p4;
    if(hi1<lo1){ float t=lo1; lo1=hi1; hi1=t; }
    if(hi2<lo2){ float t=lo2; lo2=hi2; hi2=t; }
    float m1=(lo1+hi1)*0.5f;
    float m2=(lo2+hi2)*0.5f;
    float r=leaf_088933e8(m1,m2);
    float d1=m1-lo1;
    float maxd=m2-lo2;
    if((m2-lo2)<d1) goto T; maxd=m2-lo2; goto E; T: maxd=d1; E: ;
    actor[115]&=~256u;
    float values[4]; values[0]=m1; values[1]=m2; values[2]=r;
    applyAction_08ace418(actor,0x18,values,maxd,r);
    return 0;
}
