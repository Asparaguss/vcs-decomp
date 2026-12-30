#include "../actions_core/actions.hpp"
namespace clean_named {struct Ped;extern "C" int keepPed(Ped*);}
namespace clean_actions {
static inline int controlled(Actor* actor){return clean_named::keepPed(reinterpret_cast<clean_named::Ped*>(actor));}
struct Context {Byte prefix[0x894];U value;};
static inline U actionContext(Actor* actor){return reinterpret_cast<Context*>(actor)->value;}
static inline Byte defaultAt(int i){Byte* d=actionTable->defaults;return d[i];}
extern "C" {
bool actionGroup(Actions* actions,int group,int code)
{
    int i=0;
    while(actions->groups[group][i]!=255){if(actions->groups[group][i]==code)return true;++i;}
    return false;
}

Byte selectAction(State* self,Actor* who,Byte before,Byte after,bool allow)
{
    Byte* defaults=actionTable->defaults;
    Byte normal=defaults[0],alternate=defaults[1];
    if(self->target && who->status==17 && (actionContext(who)||controlled(who))){
        if(allow && after==normal)after=alternate;
    }else if(after==alternate && before!=normal)after=normal;
    if(rule(after)->has(32))after=defaultAt(5);
    return after;
}

void prepareAction(State* self,Actor* who,bool restart)
{
    if(self->has(0x400))unlinkActors(self,who,restart);
    if(self->has(0x200)&&self->target&&self->target->isActor()){
        Actor* partner=self->target;
        if(partner&&partner->state()->has(0x400))unlinkActors(partner->state(),partner,false);
    }
}
}
}
