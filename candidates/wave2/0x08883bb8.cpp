typedef unsigned U; typedef unsigned char Byte; typedef unsigned short Half;
struct State{Byte pad0[518]; Half timer; Byte pad1; Byte flag; Byte pad2[2]; Byte target;};
extern "C" int helper_0897f7f0(State*);
extern "C" int update_08883bb8(State* s){
    int active=0; if(helper_0897f7f0(s)) active=1;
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
