// Script command at 0x08abbdc8: a test whose outcome is always false.
// It folds "false" into the thread's condition state (so only the thread's
// inversion flag decides the result) and then runs the shared command tail.
#include "../../src/script_labels/script_labels.hpp"
extern "C" {
void invoke_0886309c(ScriptThread*);
int testNever_08abbdc8(ScriptThread* t){
    // Same steps as combineTest in src/grid_checks, written out here because
    // SNC also emits an inline helper out of line under -g and the candidate
    // object may only hold the listed function.
    bool ok=false;
    bool result=ok!=bool(t->inverted);
    if(!t->remaining)t->accepted=result;
    else if(t->remaining--<=8)t->accepted=result&bool(t->accepted);
    else{
        t->accepted=result|bool(t->accepted);
        if(t->remaining<21)t->remaining=0;
    }
    invoke_0886309c(t);
    return 0;
}
}
