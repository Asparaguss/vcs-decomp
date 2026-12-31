typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void writeScriptArguments(ScriptThread*,U*,short);
int probe(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    int v=scriptParameters_08bc7408[1]&~scriptParameters_08bc7408[0];
    scriptParameters_08bc7408[1]=v;
    scriptParameters_08bc7408[0]=v;
    writeScriptArguments(t,&t->cursor,1);
    return 0;
}
}
