typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern int stat_08bb3d4c;
extern float stat_08bb3d50;
int handler_88867e0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    stat_08bb3d4c = stat_08bb3d4c > scriptParameters_08bc7408[0] ? stat_08bb3d4c : scriptParameters_08bc7408[0];
    stat_08bb3d50 = stat_08bb3d50 > ((float*)scriptParameters_08bc7408)[1] ? stat_08bb3d50 : ((float*)scriptParameters_08bc7408)[1];
    return 0;
}
}
