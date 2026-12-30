#include "../emitter/emitter.hpp"
#include "../script_state/script_state.hpp"
namespace clean_script_emitter {
using clean_script_state::State;
using clean_script_state::newScriptTable;
using clean_script_state::reallocateVector;
extern "C" {
Prototype* allocatePrototype(State*);
void closeLocals(Lexer*,int);
void* growVector(void*,void*,int*,int,int,const char*);
extern const char nestedLimit[];
void recordExpression(Expression*,int,int);

void beginBuilder(Lexer* lexer,Builder* next){
    Prototype* proto=allocatePrototype(static_cast<State*>(lexer->state));
    next->proto=proto;
    next->previous=lexer->current;
    next->lexer=lexer;
    next->state=lexer->state;
    lexer->current=next;
    next->pc=0;
    next->lastTarget=0;
    next->pending=NoJump;
    next->freeReg=0;
    next->constantCount=0;
    next->constants=newScriptTable(static_cast<State*>(lexer->state),0,0);
    next->childCount=0;
    next->localCount=0;
    next->active=0;
    next->at14=0;
    proto->source=lexer->source;
    proto->maxStack=2;
}
void finishBuilder(Lexer* lexer){
    Builder* current=lexer->current;
    State* state=static_cast<State*>(lexer->state);
    Prototype* p=current->proto;
    closeLocals(lexer,0);
    emitABC(current,27,0,1,0);
    p->code=static_cast<U*>(reallocateVector(state,p->code,p->codeCapacity*sizeof(U),current->pc*sizeof(U)));
    p->codeCapacity=current->pc;
    p->lines=static_cast<int*>(reallocateVector(state,p->lines,p->lineCapacity*sizeof(int),current->pc*sizeof(int)));
    p->lineCapacity=current->pc;
    p->values=static_cast<Constant*>(reallocateVector(state,p->values,p->constantCapacity*sizeof(Constant),current->constantCount*sizeof(Constant)));
    p->constantCapacity=current->constantCount;
    p->children=static_cast<Prototype**>(reallocateVector(state,p->children,p->childCapacity*sizeof(Prototype*),current->childCount*sizeof(Prototype*)));
    p->childCapacity=current->childCount;
    p->locals=static_cast<Local*>(reallocateVector(state,p->locals,p->localCapacity*sizeof(Local),current->localCount*sizeof(Local)));
    p->localCapacity=current->localCount;
    p->names=static_cast<void**>(reallocateVector(state,p->names,p->nameCapacity*sizeof(void*),p->namesUsed*sizeof(void*)));
    p->nameCapacity=p->namesUsed;
    lexer->current=current->previous;
}
struct Child : Builder { Expression captures[32]; };
void attachChild(Lexer* lexer,Child* child,Expression* out){
    Builder* outer=lexer->current;
    Prototype* p=outer->proto;
    if(outer->childCount+1>p->childCapacity)
        p->children=static_cast<Prototype**>(growVector(lexer->state,p->children,&p->childCapacity,sizeof(Prototype*),0x3ffff,nestedLimit));
    p->children[outer->childCount++]=child->proto;
    recordExpression(out,Relative,emitABx(outer,34,0,outer->childCount-1));
    for(int i=0;i<child->proto->namesUsed;++i){
        emitABC(outer,child->captures[i].kind==5?0:4,0,child->captures[i].index,0);
    }
}
}
}
