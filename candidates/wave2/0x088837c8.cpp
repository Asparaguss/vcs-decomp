typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void callback_089d0360(void*,short);
extern int scriptParameters_08bc7408[32];
extern Byte data_089cc0c0[64];
}
extern "C" int registerShort_088837c8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    callback_089d0360(data_089cc0c0,(short)scriptParameters_08bc7408[0]);
    return 0;
}
