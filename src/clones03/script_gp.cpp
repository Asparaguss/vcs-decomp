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
extern ObjectPool* objectPool_08badf08;
void opcodeAction_088f2ddc(int);
void opcodeAction_0890efdc(int);
void opcodeAction_0890f004(int);
void opcodeAction_08990bd4(int);
void opcodeAction_08990bf0(int);
void opcodeAction_08990c0c(int);
void opcodeAction_08991098(int);
void opcodeAction_089910b0(int);
void opcodeAction_08ab3e3c(int);
void opcodePair_089910e8(int,int);
void opcodePair_08991110(int,int);
void opcodePair_08991154(int,int);
void opcodePair_08991198(int,int);
void opcodePair_089911dc(int,int);
void opcodePair_08991220(int,int);
void opcodePair_08991264(int,int);
void opcodePair_089912a8(int,int);
void opcodePair_089912e8(int,int);
void opcodePair_08991328(int,int);
void opcodeShort_0896d6bc(short);
void opcodeShort_08afb4e0(short);
void opcodeShort_08afb4e8(short);
void orderTarget_08818d20(void*,int,int,U*);
U* resolveHandle_08b65c68(ObjectPool*,int);
U* resolveHandle_08b65cc4(ObjectPool*,int);
U* resolveHandle_08b65d28(ObjectPool*,int);
extern int scriptCounter_08bb3d04;
extern int scriptCounter_08bb3d08;
extern int scriptCounter_08bb3d64;
extern int scriptCounter_08bb3d6c;
extern int scriptCounter_08bb3d70;
extern int scriptCounter_08bb3d74;
extern int scriptCounter_08bb3d78;
extern int scriptCounter_08bb3d7c;
extern int scriptCounter_08bb3d80;
extern int scriptCounter_08bb3d84;
extern int scriptCounter_08bb3d88;
extern int scriptCounter_08bb3d8c;
extern int scriptCounter_08bb3d90;
extern int scriptCounter_08bb3d94;
extern int scriptCounter_08bb3d98;
extern int scriptCounter_08bb3d9c;
extern int scriptCounter_08bb3da0;
extern int scriptCounter_08bb3db0;
extern int scriptCounter_08bb3db4;
extern int scriptCounter_08bb3db8;
extern int scriptParameters_08bc7408[32];
extern Byte scriptToggle_08babc18;
extern Byte scriptToggle_08bad9ad;
extern Byte scriptToggle_08bad9ae;
extern Byte scriptToggle_08bb3b88;
extern U scriptTotal_08bb3d34;
extern U scriptTotal_08bb3dc8;
extern U scriptTotal_08bb3dcc;
extern U scriptTotal_08bb3dd4;
extern U scriptValue_08bb3d0c;
extern U scriptValue_08bb3d10;
extern U scriptValue_08bb3d38;

int dispatchOne_088843cc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_0890efdc(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_08884408(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_0890f004(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_08886168(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_08990bf0(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_088862c4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_089910b0(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_08886300(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_08990bd4(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_08886440(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_08990c0c(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_089de74c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_08ab3e3c(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_089e1b54(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_088f2ddc(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchOne_08aa042c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeAction_08991098(scriptParameters_08bc7408[0]);
    return 0;
}

int dispatchTwo_08886d94(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_08991328(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08886de0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_089911dc(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08886e2c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_08991198(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08886e78(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_08991154(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08886ec4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_08991110(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08886f10(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_089910e8(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_088870e4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_08991264(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08887130(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_08991220(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_088871ec(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_089912e8(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int dispatchTwo_08887238(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    opcodePair_089912a8(scriptParameters_08bc7408[0],scriptParameters_08bc7408[1]);
    return 0;
}

int keepMaximum_08885f00(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d04=scriptCounter_08bb3d04 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d04 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08885f54(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d08=scriptCounter_08bb3d08 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d08 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_088868b0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d64=scriptCounter_08bb3d64 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d64 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886a00(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d74=scriptCounter_08bb3d74 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d74 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886a54(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d78=scriptCounter_08bb3d78 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d78 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886aa8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d7c=scriptCounter_08bb3d7c > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d7c : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886afc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d80=scriptCounter_08bb3d80 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d80 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886b50(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d84=scriptCounter_08bb3d84 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d84 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886ba4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d88=scriptCounter_08bb3d88 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d88 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_08886bf8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d8c=scriptCounter_08bb3d8c > scriptParameters_08bc7408[0] ? scriptCounter_08bb3d8c : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_088872d8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3db4=scriptCounter_08bb3db4 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3db4 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMaximum_0888732c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3db8=scriptCounter_08bb3db8 > scriptParameters_08bc7408[0] ? scriptCounter_08bb3db8 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886958(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d6c=scriptCounter_08bb3d6c < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d6c : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_088869ac(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d70=scriptCounter_08bb3d70 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d70 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886c4c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d90=scriptCounter_08bb3d90 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d90 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886ca0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d94=scriptCounter_08bb3d94 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d94 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886cf4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d98=scriptCounter_08bb3d98 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d98 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886f5c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3d9c=scriptCounter_08bb3d9c < scriptParameters_08bc7408[0] ? scriptCounter_08bb3d9c : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08886fb0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3da0=scriptCounter_08bb3da0 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3da0 : scriptParameters_08bc7408[0];
    return 0;
}

int keepMinimum_08887284(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptCounter_08bb3db0=scriptCounter_08bb3db0 < scriptParameters_08bc7408[0] ? scriptCounter_08bb3db0 : scriptParameters_08bc7408[0];
    return 0;
}

int assignPeerTask_0880847c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,9,target);
    return 0;
}

int assignPeerTask_088084f8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,11,target);
    return 0;
}

int assignPeerTask_08808574(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,12,target);
    return 0;
}

int assignPeerTask_08808bf0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,13,target);
    return 0;
}

int assignPeerTask_08808c6c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,46,target);
    return 0;
}

int assignTargetTask_0880866c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,17,target);
    return 0;
}

int assignTargetTask_088086e8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,18,target);
    return 0;
}

int assignTargetTask_08808764(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65d28(objectPool_08badf08,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,21,target);
    return 0;
}

int assignTargetTask_088087e0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,22,target);
    return 0;
}

int assignTargetTask_08808b74(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    actor[115]&=~256u;
    assignTask_08acd698(actor,41,target);
    return 0;
}

int directTarget_08af2858(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],9,target);
    return 0;
}

int directTarget_08af28c0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],11,target);
    return 0;
}

int directTarget_08af2928(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],12,target);
    return 0;
}

int directTarget_08af2990(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],16,target);
    return 0;
}

int directTarget_08af29f8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],17,target);
    return 0;
}

int directTarget_08af2a60(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],18,target);
    return 0;
}

int directTarget_08af2ac8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65d28(objectPool_08badf08,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],21,target);
    return 0;
}

int directTarget_08af2b30(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],22,target);
    return 0;
}

int directTarget_08af2e54(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],41,target);
    return 0;
}

int directTarget_08af2ebc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],13,target);
    return 0;
}

int directTarget_08af2f24(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[1]);
    orderTarget_08818d20(getDirector_088188d8(),scriptParameters_08bc7408[0],46,target);
    return 0;
}

int assignActorTask_088080e4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    actor[115]&=~256u;
    assignAction_08acd4bc(actor,1);
    return 0;
}

int dispatchShort_089d83dc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeShort_0896d6bc(short(scriptParameters_08bc7408[0]));
    return 0;
}

int dispatchShort_08a878e0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeShort_08afb4e0(short(scriptParameters_08bc7408[0]));
    return 0;
}

int dispatchShort_08a87924(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeShort_08afb4e8(short(scriptParameters_08bc7408[0]));
    return 0;
}

int consumeArguments_088864b8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08886710(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08932db0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,4,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57a7c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,6,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57aa8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57ad4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57bf4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57d68(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,10,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57d94(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,6,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57dc0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57dec(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int consumeArguments_08a57e18(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    return 0;
}

int addCounter_08886548(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptTotal_08bb3d34+=scriptParameters_08bc7408[0];
    return 0;
}

int addCounter_088874d4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptTotal_08bb3dc8+=scriptParameters_08bc7408[0];
    return 0;
}

int addCounter_08887518(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptTotal_08bb3dcc+=scriptParameters_08bc7408[0];
    return 0;
}

int addCounter_088875b0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptTotal_08bb3dd4+=scriptParameters_08bc7408[0];
    return 0;
}

int setValue_08885fbc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptValue_08bb3d10=scriptParameters_08bc7408[0];
    return 0;
}

int setValue_0888647c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptValue_08bb3d0c=scriptParameters_08bc7408[0];
    return 0;
}

int setValue_0888658c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptValue_08bb3d38=scriptParameters_08bc7408[0];
    return 0;
}

int setToggle_089d7d9c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){ scriptToggle_08bad9ad=1; goto done; }
    scriptToggle_08bad9ad=0;
done:
    return 0;
}

int setToggle_089d8000(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){ scriptToggle_08bad9ae=1; goto done; }
    scriptToggle_08bad9ae=0;
done:
    return 0;
}

int setToggle_089e01e4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){ scriptToggle_08bb3b88=1; goto done; }
    scriptToggle_08bb3b88=0;
done:
    return 0;
}

int setToggle_08b1d4f8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){ scriptToggle_08babc18=1; goto done; }
    scriptToggle_08babc18=0;
done:
    return 0;
}
}
