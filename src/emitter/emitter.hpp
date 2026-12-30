#ifndef VCS_SCRIPT_EMITTER_HPP
#define VCS_SCRIPT_EMITTER_HPP
namespace clean_script_emitter {
typedef unsigned U;
typedef unsigned char Byte;
struct Constant {
    int type;
    union {void* ref;float value;U word;} data;
};
struct Local { void* name; int begin,end; };
struct Prototype {
    U prefix[2];
    Constant* values;
    U* code;
    Prototype** children;
    int* lines;
    Local* locals;
    void** names;
    void* source;
    int nameCapacity;
    int constantCapacity;
    int codeCapacity,lineCapacity;
    int childCapacity,localCapacity,sourceLine;
    U at40;
    Byte namesUsed,parameters,variable,maxStack;
};
struct Builder;
struct Lexer {
    U prefix[2];
    int line;
    U pending[4];
    Builder* current;
    void* state;
    U at24,at28;
    void* source;
};
struct Builder {
    Prototype* proto;
    void* constants;
    Builder* previous;
    Lexer* lexer;
    void* state;
    U at14;
    int pc,lastTarget,pending,freeReg;
    int constantCount;
    int childCount,localCount;
    int active;
};
struct Expression {
    int kind,index,aux,yes,no;
};
typedef char CheckEmitter[(sizeof(Prototype)==72 && sizeof(Builder)==56 && sizeof(Expression)==20 && sizeof(Constant)==8) ? 1 : -1];
enum { Relative=10,Fixed=11,Call=12,Concat=19,Join=5,LogicalAnd=12,LogicalOr=13 };
enum { NoJump=-1,JumpBias=131071,NoReg=255,RegLimit=250,Test=24 };
extern "C" {
void loadNil(Builder*,int,int);
void discharge(Builder*,Expression*);
void appendJumps(Builder*,int*,int);
void expressionValue(Builder*,Expression*);
void freeValue(Builder*,Expression*);
void nextRegister(Builder*,Expression*);
int operand(Builder*,Expression*);
void finishOperator(Builder*,Expression*,int,int,int);
int appendInstruction(Builder*,U,int);
int emitABC(Builder*,int,U,U,U);
int emitABx(Builder*,int,U,U);
int emitTest(Builder*,int,int,int,int);
void flushJumps(Builder*);
int emitJump(Builder*);
void setJump(Builder*,int,int);
int markTarget(Builder*);
int followJump(Builder*,int);
U* controlWord(Builder*,int);
int needsValue(Builder*,int,int);
void patchTest(U*,int);
void patchBranches(Builder*,int,int,int,int,int,int);
void patchList(Builder*,int,int);
void patchHere(Builder*,int);
void checkStack(Builder*,int);
void reserveRegisters(Builder*,int);
void freeRegister(Builder*,int);
int rememberValue(Builder*,Constant*,Constant*);
int stringConstant(Builder*,void*);
int numberConstant(Builder*,float);
int nilConstant(Builder*);
void setResults(Builder*,Expression*,int);
int loadBoolean(Builder*,int,int,int);
void forceRegister(Builder*,Expression*);
void dischargeTo(Builder*,Expression*,int);
void storeExpression(Builder*,Expression*,int);
int anyRegister(Builder*,Expression*);
void invertJump(Builder*,Expression*);
void indexExpression(Builder*,Expression*,Expression*);
}
}
#endif
