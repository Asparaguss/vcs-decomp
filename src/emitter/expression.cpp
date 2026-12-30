#include "emitter.hpp"
namespace clean_script_emitter {
extern "C" {
void setResults(Builder* b,Expression* x,int count)
{
    if(x->kind==Call){
        U& word=b->proto->code[x->index];
        word=(word&~0x7fc0u)|((U(count+1)<<6)&0x7fc0u);
        if(count==1){
            x->kind=Fixed;
            x->index=b->proto->code[x->index]>>24;
        }
    }
}
int loadBoolean(Builder* b,int reg,int flag,int skip)
{
    markTarget(b);
    return emitABC(b,2,reg,flag,skip);
}
void forceRegister(Builder* b,Expression* x)
{
    if(x->kind!=Fixed){
        reserveRegisters(b,1);
        dischargeTo(b,x,b->freeReg-1);
    }
}
void storeExpression(Builder* b,Expression* x,int reg)
{
    dischargeTo(b,x,reg);
    if(x->kind==9)appendJumps(b,&x->yes,x->index);
    if(x->yes!=x->no){
        int no=NoJump,yes=NoJump;
        if(needsValue(b,x->yes,1) || needsValue(b,x->no,0)){
            int skip=NoJump;
            if(x->kind!=9)skip=emitJump(b);
            no=loadBoolean(b,reg,0,1);
            yes=loadBoolean(b,reg,1,0);
            patchHere(b,skip);
        }
        int end=markTarget(b);
        patchBranches(b,x->no,no,NoReg,end,reg,no);
        patchBranches(b,x->yes,end,reg,yes,NoReg,yes);
    }
    x->no=x->yes=NoJump;
    x->index=reg;
    x->kind=Fixed;
}
void nextRegister(Builder* b,Expression* x)
{
    discharge(b,x);
    freeValue(b,x);
    reserveRegisters(b,1);
    storeExpression(b,x,b->freeReg-1);
}
int anyRegister(Builder* b,Expression* x)
{
    discharge(b,x);
    if(x->kind==Fixed){
        if(x->yes==x->no)return x->index;
        if(x->index>=b->active){
            storeExpression(b,x,x->index);
            return x->index;
        }
    }
    nextRegister(b,x);
    return x->index;
}
void expressionValue(Builder* b,Expression* x)
{
    if(x->yes!=x->no)anyRegister(b,x);
    else discharge(b,x);
}
int operand(Builder* b,Expression* x)
{
    expressionValue(b,x);
    switch(x->kind){
    case 1:
        if(b->constantCount+RegLimit>=512)break;
        x->index=nilConstant(b);
        x->kind=4;
        return x->index+RegLimit;
    case 4:
        if(x->index+RegLimit<512)return x->index+RegLimit;
        break;
    default:break;
    }
    return anyRegister(b,x);
}
void invertJump(Builder* b,Expression* x)
{
    U* ctrl=controlWord(b,x->index);
    *ctrl=(*ctrl&0xffffff)|((U(!(*ctrl>>24))<<24)&0xff000000);
}
void indexExpression(Builder* b,Expression* x,Expression* key)
{
    x->aux=operand(b,key);
    x->kind=8;
}
}
}
