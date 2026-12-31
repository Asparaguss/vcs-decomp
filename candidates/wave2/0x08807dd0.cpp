typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
int leaf_08906de4(U*);
float leaf_088933e8(float,float);
void leaf_0890b900(U*);
void writeWord_0890ff54(U*,int);
void applyParam_0891ca20(U*,float*,int,int,int,int,float);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
#define SCALAR(i) (*reinterpret_cast<float*>(&scriptParameters_08bc7408[i]))
extern "C" int applyAction_08807dd0(ScriptThread* t){
    do {
        collectParameters_0886589c(t,&t->cursor,6,scriptParameters_08bc7408);
        U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
        if(actor[557]==0x10 || !leaf_08906de4(actor) || actor[557]==0x11) return 0;
        float a=SCALAR(1);
        float b=SCALAR(2);
        float c=SCALAR(3);
        c=(c==-100.0f || c<=-250.0f)?leaf_088933e8(a,b):c;
        float d=SCALAR(4);
        int e=scriptParameters_08bc7408[5];
        int k; switch(e){case 0:k=2;break; case 1:k=4;break; default:k=2;}
        leaf_0890b900(actor);
        writeWord_0890ff54(actor,0);
        float values[4]; values[0]=a; values[1]=b; values[2]=c;
        applyParam_0891ca20(actor,values,k,0,0,0xF423F,d);
        return 0;
    } while(0);
}
