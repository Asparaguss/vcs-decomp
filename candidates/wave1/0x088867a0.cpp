typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void func_08991514(int);
extern int scriptParameters_08bc7408[32];
int handler_88867a0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    func_08991514(scriptParameters_08bc7408[0]&0xff);
    return 0;
}
}
