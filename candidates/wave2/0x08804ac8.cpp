typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct ScriptThread {
    U prefix[4];
    U cursor;
    Byte pad1[498];
    Half timer;
    Byte pad2;
    Byte state;
    Byte pad3[2];
    Byte flag;
};
extern "C" {
extern int scriptParameters_08bc7408[32];
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void writeScriptArguments(ScriptThread*,U*,short);
}
#define APPLY(t,v) do { \
    bool value = (v); \
    if ((t)->timer == 0) { \
        (t)->state = value; \
    } else { \
        unsigned short old = (t)->timer--; \
        if (old < 9) { \
            (t)->state = value & ((t)->state != 0); \
        } else { \
            (t)->state = value | ((t)->state != 0); \
            if ((t)->timer < 21) (t)->timer = 0; \
        } \
    } \
} while (0)
extern "C" int probe(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    int mask = scriptParameters_08bc7408[1] & scriptParameters_08bc7408[0];
    int flag = t->flag != 0;
    if (mask != 0) {
        APPLY(t, flag ^ 1);
        return 0;
    } else {
        APPLY(t, flag);
        return 0;
    }
}
