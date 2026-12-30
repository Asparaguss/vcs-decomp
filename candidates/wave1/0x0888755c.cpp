typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern U stat_08bb3dd0;
int handler_888755c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    stat_08bb3dd0 = stat_08bb3dd0 > scriptParameters_08bc7408[0] ? stat_08bb3dd0 : scriptParameters_08bc7408[0];
    return 0;
}
}
