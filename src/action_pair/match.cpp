#include "../actions_core/actions.hpp"
namespace clean_actions {
extern "C" {
static inline bool atDefault(State* s,int i,Actions* d){int code=s->code();return d->defaults[i]==code;}
Byte matchActionPair(Actions* data,Actor* other)
{
    State* state=other->state();
    int result=false;
    if(atDefault(state,0,data)||atDefault(state,1,data))result=true;
    return result;
}
}
}
