typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void writeScriptArguments(ScriptThread*,U*,short);
U randomWord();
long long __muldi3(long long,long long);
int probe(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    int a=scriptParameters_08bc7408[0];
    int b=scriptParameters_08bc7408[1];
    scriptParameters_08bc7408[0]=(int)((long long)a+(((long long)randomWord()*(long long)(b-a))>>31));
    writeScriptArguments(t,&t->cursor,1);
    return 0;
}
}
