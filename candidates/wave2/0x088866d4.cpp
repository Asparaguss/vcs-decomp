typedef unsigned U; typedef unsigned short Half;
struct ScriptThread{U prefix[4];U cursor;};
extern "C" {
extern Half stat_08bb3d3e;
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
int fn_088866d4(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    stat_08bb3d3e=(Half)scriptParameters_08bc7408[0];
    return 0;
}
}
