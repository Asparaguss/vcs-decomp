typedef unsigned U;
struct State { float meter; void* clip; U flags; };
extern "C" int finishAction(State* self,float fraction){
    U flags=self->flags;
    int result;
    if(flags&0x100 && (fraction>=1.f || fraction<=0.5f)) goto one;
    result=0;
    goto done;
one:
    result=1;
done:
    if(fraction>0.5f){self->flags=flags|0x100;return result;}
    self->flags=flags&~0x100;
    return result;
}
