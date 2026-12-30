// US VCS script handlers. Layout and service names are provisional.
// Collector advances the cursor before subsequent reads of the argument array.
typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void assignAction_08acd4bc(U*,int);
void assignTask_08acd698(U*,int,U*);
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void* getDirector_088188d8();
extern ObjectPool* objectPool_08badef8;
extern ObjectPool* objectPool_08badefc;
void opcodeAction_0897f3cc(int);
void opcodePair_0899136c(int,int);
void opcodeShort_0896d60c(short);
void orderAction_08818bd4(void*,int,int);
void orderTarget_08818d20(void*,int,int,U*);
U* resolveHandle_08b65c68(ObjectPool*,int);
U* resolveHandle_08b65cc4(ObjectPool*,int);
extern int scriptCounter_08bb3d00;
extern int scriptCounter_08bb3d68;
extern int scriptParameters_08bc7408[32];
extern Byte scriptToggle_08bb32b9;
extern U scriptTotal_08bb3d18;
extern U scriptValue_08bad894;

int dispatchOne_08883b5c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_0897f3cc(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchTwo_08886d48(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_0899136c(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int keepMaximum_08885eac(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d00=scriptCounter_08bb3d00 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d00 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886904(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d68=scriptCounter_08bb3d68 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d68 : scriptParameters_08bc7408[0];
    return 0;
}

int assignPeerTask_08808400(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,8,target);
    return 0;
}

int assignTargetTask_088085f0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,16,target);
    return 0;
}

int directTarget_08af27f0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],8,target);
    return 0;
}

int assignActorTask_08807f54(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    actor[115]&=~256u;
    assignAction_08acd4bc(actor,1);
    return 0;
}

int directAction_08af2524(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    orderAction_08818bd4(getDirector_088188d8(),scriptParameters_08bc7408[0],1);
    return 0;
}

int dispatchShort_089d82b0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeShort_0896d60c(short(scriptParameters_08bc7408[0]));
    return 0;
}

int consumeArguments_088861c4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int addCounter_0888600c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptTotal_08bb3d18+=scriptParameters_08bc7408[0];
    return 0;
}

int setValue_0888417c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptValue_08bad894=scriptParameters_08bc7408[0];
    return 0;
}

int setToggle_0898fbe4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){ scriptToggle_08bb32b9=1; goto done; }
    scriptToggle_08bb32b9=0;
done:
    return 0;
}
}
