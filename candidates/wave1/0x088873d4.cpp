typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern volatile int unlockStage1, unlockStage2, unlockStage3;
extern float stat_08bb3cf0, stat_08bb3cf4;
int handler_88873d4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    switch(scriptParameters_08bc7408[0]){
    case 0:
        if(scriptParameters_08bc7408[1]) unlockStage1=1; else unlockStage1=0;
        break;
    case 1:
        if(scriptParameters_08bc7408[1]) unlockStage2=1; else unlockStage2=0;
        break;
    case 2:
        if(scriptParameters_08bc7408[1]) unlockStage3=1; else unlockStage3=0;
        break;
    case 3:
        if(scriptParameters_08bc7408[1]) stat_08bb3cf0=stat_08bb3cf4;
        break;
    default: break;
    }
    return 0;
}
}
