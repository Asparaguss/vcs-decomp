typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
float leaf_088933e8(float,float);
void applyAction_08acdf58(U*,int,float*);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
extern "C" int applyAction_0880819c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    float* params=reinterpret_cast<float*>(scriptParameters_08bc7408);
    float a=params[1];
    float b=params[2];
    float c=params[3];
    if(c==-100.0f || c<=-250.0f) c=leaf_088933e8(a,b);
    actor[115]&=~256u;
    float values[4]; values[0]=a; values[1]=b; values[2]=c;
    applyAction_08acdf58(actor,4,values);
    return 0;
}
