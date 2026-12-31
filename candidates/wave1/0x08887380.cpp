typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern int stat_08bfa450[24];
int handler_8887380(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    stat_08bfa450[scriptParameters_08bc7408[0]-1]++;
    return 0;
}
}
