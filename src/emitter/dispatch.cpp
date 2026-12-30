#include "emitter.hpp"
namespace clean_script_emitter {
extern "C" {
void discharge(Builder* b,Expression* x)
{
    switch(x->kind){
    case 5:
        x->kind=Fixed;
        break;
    case 6:
        x->index=emitABC(b,4,0,x->index,0);
        x->kind=Relative;
        break;
    case 7:
        x->index=emitABx(b,5,0,x->index);
        x->kind=Relative;
        break;
    case 8:
        freeRegister(b,x->aux);
        freeRegister(b,x->index);
        x->index=emitABC(b,6,0,x->index,x->aux);
        x->kind=Relative;
        break;
    case Call:
        setResults(b,x,1);
        break;
    default:break;
    }
}
void dischargeTo(Builder* b,Expression* x,int reg)
{
    discharge(b,x);
    switch(x->kind){
    case 1:
        loadNil(b,reg,1);
        break;
    case 2:
    case 3:
        emitABC(b,2,reg,x->kind==2,0);
        break;
    case 4:
        emitABx(b,1,reg,x->index);
        break;
    case Relative:{
        U& word=b->proto->code[x->index];
        word=(word&0x00ffffff)|((U(reg)<<24)&0xff000000);
        break;
    }
    case Fixed:
        if(reg!=x->index)emitABC(b,0,reg,x->index,0);
        break;
    default:return;
    }
    x->index=reg;
    x->kind=Fixed;
}
}
}
