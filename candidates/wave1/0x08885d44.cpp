typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern float scriptFloatA_08bb3d00;
extern float scriptFloatB_08bb3d04;
}
int advanceFloat_08885d44(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptFloatA_08bb3d00+=(float)scriptParameters_08bc7408[0];
    if(scriptFloatA_08bb3d00==scriptFloatB_08bb3d04-1.0f)scriptFloatA_08bb3d00+=1.0f;
    if(scriptFloatA_08bb3d00>scriptFloatB_08bb3d04)scriptFloatA_08bb3d00=scriptFloatB_08bb3d04;
    return 0;
}
