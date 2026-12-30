#include "../script_state/script_state.hpp"
namespace clean_math_scripts {
using clean_script_state::State;
using clean_script_state::Value;
using clean_script_state::U;
struct Method { const char* name; int (*run)(State*); };
extern "C" {
Value* specialScriptValue(State*,int);
Value* asScriptNumber(Value*,Value*);
void scriptTypeError(State*,int,int);
void setLibrarySeed(U);
void pushScriptNumber(State*,float);
void pushScriptKey(State*,const char*,U);
void assignScriptPair(State*,int);
void registerScriptLibrary(State*,const char*,const Method*,int);
extern const Method scriptMathMethods[8];
extern const char scriptMathName[5],scriptPiName[3];
Value* scriptValueAt(State*,int);
int scriptArgumentCount(State*);
int scriptIsNumber(State*,int);
float scriptToNumber(State*,int);
float scriptCheckNumber(State*,int);

// Positive indices address one-based slots in the current stack allocation.
// Nonpositive indices are delegated to the VM's separate index handler.

Value* scriptValueAt(State* state,int index)
{
    if(index>0){
        Value* v=state->base+(index-1);
        if(v>=state->top)return 0;
        return v;
    }
    return specialScriptValue(state,index);
}

int scriptArgumentCount(State* state)
{
    return state->top-state->base;
}

// Type 3 holds a float. Conversion can instead provide a temporary numeric slot.
// A returned zero still requires a separate validity check at the API boundary.

int scriptIsNumber(State* state,int index)
{
    Value temporary;
    Value* v=scriptValueAt(state,index);
    return v && (v->type==3 || asScriptNumber(v,&temporary));
}

float scriptToNumber(State* state,int index)
{
    Value temporary;
    Value* v=scriptValueAt(state,index);
    if(v && (v->type==3 || (v=asScriptNumber(v,&temporary))))return v->data.number;
    return 0.0f;
}

float scriptCheckNumber(State* state,int index)
{
    float value=scriptToNumber(state,index);
    if(value==0.0f && !scriptIsNumber(state,index))scriptTypeError(state,index,3);
    return value;
}

int scriptAbs(State* state)
{
    pushScriptNumber(state,__builtin_allegrex_abs_s(scriptCheckNumber(state,1)));
    return 1;
}

// The two comparisons deliberately keep the call and assignment together.
// The max loop updates on a failed <= comparison, including unordered values.

int scriptMin(State* state)
{
    int i;
    int count=scriptArgumentCount(state);
    float result=scriptCheckNumber(state,1);
    for(i=2;i<=count;++i){
        float x;
        if ((x = scriptCheckNumber(state,i)) < result) result=x;
    }
    pushScriptNumber(state,result);
    return 1;
}

int scriptMax(State* state)
{
    int i;
    int count=scriptArgumentCount(state);
    float result=scriptCheckNumber(state,1);
    for(i=2;i<=count;++i){
        float x;
        if (!((x = scriptCheckNumber(state,i)) <= result)) result=x;
    }
    pushScriptNumber(state,result);
    return 1;
}

int scriptRandomSeed(State* state)
{
    setLibrarySeed(int(scriptCheckNumber(state,1)));
    return 0;
}

int openScriptMath(State* state)
{
    registerScriptLibrary(state,scriptMathName,scriptMathMethods,0);
    pushScriptKey(state,scriptPiName,2);
    pushScriptNumber(state,3.14159265358979323846f);
    assignScriptPair(state,-3);
    return 1;
}
}
}
