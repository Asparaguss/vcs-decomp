// Script instruction construction, US 08abddec through 08abe277.
// Only the guest fields touched by these routines are described here.
#include "emitter.hpp"
namespace clean_script_emitter {
extern "C" {
void* growVector(void*,void*,int*,int,int,const char*);
extern const int compareCodes[6];
extern const char codeOverflow[];

// 08abddec. Operators 6 through 11 use six external comparison opcodes.
void finishOperator(Builder* builder,Expression* out,int op,int left,int right)
{
    if(op<5){
        out->index=emitABC(builder,op+12,0,left,right);
        out->kind=Relative;
    }else{
        int condition=1;
        if(op>=10){
            int swap=left;
            left=right;
            right=swap;
        }else if(op==6)condition=0;
        out->index=emitTest(builder,compareCodes[op-6],condition,left,right);
        out->kind=9;
    }
}

void setLastLine(Builder* builder,int line)
{
    builder->proto->lines[builder->pc-1]=line;
}

int appendInstruction(Builder* builder,U word,int line)
{
    Prototype* proto=builder->proto;
    flushJumps(builder);
    if(builder->pc+1>proto->codeCapacity)
        proto->code=static_cast<U*>(growVector(builder->state,proto->code,&proto->codeCapacity,
            sizeof(U),0x7ffffffd,codeOverflow));
    proto->code[builder->pc]=word;
    if(builder->pc+1>proto->lineCapacity)
        proto->lines=static_cast<int*>(growVector(builder->state,proto->lines,&proto->lineCapacity,
            sizeof(int),0x7ffffffd,codeOverflow));
    proto->lines[builder->pc]=line;
    return builder->pc++;
}

int emitABC(Builder* builder,int op,U dest,U b,U c)
{
    return appendInstruction(builder,U(op)|(dest<<24)|(b<<15)|(c<<6),builder->lexer->line);
}
int emitABx(Builder* builder,int op,U dest,U index)
{
    return appendInstruction(builder,U(op)|(dest<<24)|(index<<6),builder->lexer->line);
}

// 08abe034. Patch the right concatenation in place when it is still relocatable.
void finishBinary(Builder* builder,int op,Expression* left,Expression* right)
{
    switch(op){
    case LogicalAnd:{
        discharge(builder,right);
        appendJumps(builder,&left->no,right->no);
        left->kind=right->kind;
        left->index=right->index;
        left->aux=right->aux;
        left->yes=right->yes;
        return;
    }
    case LogicalOr:{
        discharge(builder,right);
        appendJumps(builder,&left->yes,right->yes);
        left->kind=right->kind;
        left->index=right->index;
        left->aux=right->aux;
        left->no=right->no;
        return;
    }
    case Join:{
        expressionValue(builder,right);
        if(right->kind==Relative && (builder->proto->code[right->index]&63)==Concat){
            freeValue(builder,left);
            U& word=builder->proto->code[right->index];
            word=(word&0xff007fffu)|((U(left->index)<<15)&0x00ff8000u);
            left->kind=right->kind;
            left->index=right->index;
        }else{
            nextRegister(builder,right);
            freeValue(builder,right);
            freeValue(builder,left);
            left->index=emitABC(builder,Concat,0,left->index,right->index);
            left->kind=Relative;
        }
        return;
    }
    default:{
        int a=operand(builder,left);
        int b=operand(builder,right);
        freeValue(builder,right);
        freeValue(builder,left);
        finishOperator(builder,left,op,a,b);
    }
    }
}
}
}

