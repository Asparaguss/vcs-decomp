typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern int scriptParameters_08bc7408[32];
extern volatile U flag_08be3c90;
}
extern "C" int toggleFlag_08883ddc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    if(scriptParameters_08bc7408[0]){ flag_08be3c90=0; } else { flag_08be3c90=1; }
    return 0;
}
