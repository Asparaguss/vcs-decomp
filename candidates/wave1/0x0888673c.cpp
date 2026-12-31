typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern Byte scriptFlagBytes[4];
int handler_888673c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    scriptFlagBytes[scriptParameters_08bc7408[0]]=(Byte)scriptParameters_08bc7408[1];
    return 0;
}
}
