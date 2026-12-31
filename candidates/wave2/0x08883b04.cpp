typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void callback_08ac8840(int);
extern int scriptParameters_08bc7408[32];
}
extern "C" int handler_08883b04(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]) callback_08ac8840(1);
    else callback_08ac8840(0);
    return 0;
}
