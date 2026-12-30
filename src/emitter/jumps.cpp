#include "emitter.hpp"
namespace clean_script_emitter {
extern "C" {
int magnitude(int);
void syntaxError(Lexer*,const char*);
extern const char jumpTooLong[],registerLimit[];
extern const Byte opcodeModes[];

int emitJump(Builder* b)
{
    int saved=b->pending;
    b->pending=NoJump;
    int jump=emitABx(b,20,0,JumpBias-1);
    appendJumps(b,&jump,saved);
    return jump;
}
int emitTest(Builder* b,int op,int condition,int left,int right)
{
    emitABC(b,op,condition,left,right);
    return emitJump(b);
}
void setJump(Builder* b,int pc,int target)
{
    U* ins=&b->proto->code[pc];
    int offset=target-(pc+1);
    if(magnitude(offset)>JumpBias)syntaxError(b->lexer,jumpTooLong);
    *ins=(*ins&0xff00003f)|((U(offset+JumpBias)<<6)&0x00ffffc0);
}
int markTarget(Builder* b)
{
    b->lastTarget=b->pc;
    return b->pc;
}
int followJump(Builder* b,int pc)
{
    int offset=int((b->proto->code[pc]>>6)&0x3ffff)-JumpBias;
    if(offset==NoJump)return NoJump;
    return pc+1+offset;
}
U* controlWord(Builder* b,int pc)
{
    U* ins=&b->proto->code[pc];
    if(pc>=1 && (opcodeModes[ins[-1]&63]&128))return ins-1;
    return ins;
}
int needsValue(Builder* b,int list,int condition)
{
    for(;list!=NoJump;list=followJump(b,list)){
        U ctrl=*controlWord(b,list);
        if((ctrl&63)!=Test || int((ctrl>>6)&511)!=condition)return 1;
    }
    return 0;
}
void patchTest(U* ins,int reg)
{
    if(reg==NoReg)reg=(*ins>>15)&511;
    *ins=(*ins&0xffffff)|((U(reg)<<24)&0xff000000);
}
void patchBranches(Builder* b,int list,int yes,int a,int no,int c,int fallback)
{
    while(list!=NoJump){
        int next=followJump(b,list);
        U* ctrl=controlWord(b,list);
        if((*ctrl&63)!=Test)setJump(b,list,fallback);
        else if((*ctrl>>6)&511){
            patchTest(ctrl,a);
            setJump(b,list,yes);
        }else{
            patchTest(ctrl,c);
            setJump(b,list,no);
        }
        list=next;
    }
}
void flushJumps(Builder* b)
{
    patchBranches(b,b->pending,b->pc,NoReg,b->pc,NoReg,b->pc);
    b->pending=NoJump;
}
void patchList(Builder* b,int list,int target)
{
    if(target==b->pc)patchHere(b,list);
    else patchBranches(b,list,target,NoReg,target,NoReg,target);
}
void patchHere(Builder* b,int list)
{
    markTarget(b);
    appendJumps(b,&b->pending,list);
}
void appendJumps(Builder* b,int* first,int second)
{
    if(second==NoJump)return;
    if(*first==NoJump)*first=second;
    else{
        int last=*first;
        int next;
        while((next=followJump(b,last))!=NoJump)last=next;
        setJump(b,last,second);
    }
}
void checkStack(Builder* b,int count)
{
    int top=b->freeReg+count;
    if(top>b->proto->maxStack){
        if(top>=RegLimit)syntaxError(b->lexer,registerLimit);
        b->proto->maxStack=top;
    }
}
void reserveRegisters(Builder* b,int count)
{
    checkStack(b,count);
    b->freeReg+=count;
}
void freeRegister(Builder* b,int reg)
{
    if(reg>=b->active && reg<RegLimit)--b->freeReg;
}
void freeValue(Builder* b,Expression* x)
{
    if(x->kind==Fixed)freeRegister(b,x->index);
}
}
}
