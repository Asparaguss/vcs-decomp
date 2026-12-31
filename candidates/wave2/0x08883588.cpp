typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65cc4(void*,int);
void callback_08832988(void*,int);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badefc;
}
extern "C" int handler_08883588(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* rec=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]) callback_08832988(rec,1);
    else callback_08832988(rec,0);
    return 0;
}
