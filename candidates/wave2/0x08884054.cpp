typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern Byte scriptToggle_08bc7408;
}
extern "C" int setFlag_08884054(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    scriptToggle_08bc7408=(U)(scriptParameters_08bc7408[0]!=0);
    return 0;
}
