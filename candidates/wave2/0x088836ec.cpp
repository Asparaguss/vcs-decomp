typedef unsigned U; typedef unsigned char Byte; typedef unsigned short Half;
struct ScriptThread { U prefix[4]; U cursor; Byte pad[498]; Half timer; Byte pad1; Byte flag; Byte pad2[2]; Byte target; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern U scriptParameters_08d3d698[16];
int callback_089d0344(void*,short);
extern char data_0883dca0[];
}
extern "C" int handler_088836ec(ScriptThread* s){
    collectParameters_0886589c(s,&s->cursor,1,reinterpret_cast<int*>(scriptParameters_08d3d698));
    short arg=(short)scriptParameters_08d3d698[0];
    int active=0; if(callback_089d0344(data_0883dca0,arg)) active=1;
    Byte cur=(active!=0)&0xff;
    bool next=(cur&0xff)!=(s->target!=0);
    if(s->timer==0){ s->flag=next; }
    else {
        Half* p=&s->timer;
        Half old=*p; *p=old-1;
        if(old<9){ bool keep=(s->flag!=0); s->flag=next&keep; }
        else { bool keep=(s->flag!=0); s->flag=next|keep; if(s->timer<21)s->timer=0; }
    }
    return 0;
}
