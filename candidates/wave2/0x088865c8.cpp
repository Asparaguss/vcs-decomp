typedef unsigned U; typedef unsigned short Half;
struct ScriptThread{U prefix[4];U cursor;};
extern "C" {
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void opcodeByte_089914dc(U);
int fn_088865c8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    opcodeByte_089914dc(U(scriptParameters_08bc7408[0])&0xffu);
    return 0;
}
}
