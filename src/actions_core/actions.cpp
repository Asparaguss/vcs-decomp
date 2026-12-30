#include "actions.hpp"
namespace clean_actions {
extern "C" {
static inline bool inactive(Animation* a){return (a->flags&16)!=0;}
// 0881e0e4
bool matchClipFilter(int value,int requested)
{
    switch(requested){
        case 0:return value==0;
        case 2:return value==2;
        case 1:return value==1;
        case 3:return value==3;
        case 5:return value!=2;
        default:return false;
    }
}

// 0881e160
int actionPosition(Actions* actions,int id)
{
    Byte* d=actions->defaults;
    if(d[8]==id)return 3;
    if(d[9]==id)return 4;
    if(d[6]==id)return 1;
    if(d[7]==id)return 2;
    return 0;
}

// 0881e1c0
Transition* transitionAt(Rule* r,int index)
{
    if(index<r->transitionCount)return r->transitions+index;
    return rule(r->next)->transitions+(index-r->transitionCount)+1;
}

// 0881e21c
int transitionCount(Rule* r)
{
    if(r->next==255)return r->transitionCount;
    return r->transitionCount+rule(r->next)->transitionCount-1;
}

// 0881e25c
Set* setForActor(Rule* r,Actor* who)
{
    return setForWeapon(r,who->weapon());
}

// 0881e334
bool allowTransition(Transition* t,State* state)
{
    if(t->comparison==255)return true;
    int code=state->code();
    if(t->comparison<240){
        if(t->flags&64)return code!=t->comparison;
        return code==t->comparison;
    }
    if(actionGroup(actionTable,t->comparison-240,code))return !(t->flags&64);
    return (t->flags&64)!=0;
}

// 0881e3e8
bool matchesGroup(Transition* t,int group)
{
    if(t->flags&64){
        if(group+240==t->comparison)return false;
        return true;
    }
    if(group+240==t->comparison)return true;
    return false;
}

// 0881e7e0
bool spendMeter(State* state,float cost)
{
    float value=state->meter/255.f-cost;
    if(value<0.f)value=0.f;
    state->meter=value*255.f;
    return state->meter==0.f;
}

// 0881e8fc
void tickAction(State* self,Actor* who)
{
    updateAction(self,who);
    recoverMeter(self,who);
    Rule* r=rule(self->code());
    if(r->mode(8)){
        Actor* partner=self->target;
        if(partner && partner->isActor()){
            if(partner->state()->has(0x200)){
                if(canPairActors(self,who,partner))pairActors(who,partner);
            }else if(partner->terminal()){
                if(self->has(0x400))unlinkActors(self,who,false);
                resetAction(self,0,who,true);
            }
        }
    }
    float fraction=animationFraction(self,who);
    if(setForActor(r,who)->follow && !(self->flags&0x8000))
    {
        int action=self->code();
        Weapon* item=&who->slots[who->selected];
        int weapon=item->kind;
        followAction(self,who,action,weapon,0);
    }
    finishAction(self,fraction);
}

// 0881eb08
void applyDirection(State* state,Actor* who,Transition* t)
{
    if(!(who->firstFlags&0x1000))actionDirection(state,who,t->horizontal,t->vertical);
}

// 0881ecdc
void chooseTransition(State* self,Actor* actor,Rule* r,int weapon,int mode,bool success,Actor* target)
{
    Set* set=setForWeapon(r,weapon);
    if(r->behavior&0x3e0)clearObservedActor(self,actor);
    if(r->behavior&0x7c00)setActionMode(self,actor,U(r->behavior&0x7c00)>>10);
    int code=transitionResult(self,actor,set,success);
    if(code!=255 && !actor->terminal() && !self->has(0x200))
        self->change(Byte(code),actor,mode,true,target,false);
}

// 0881eec0
void clearActorFlag(State*,Actor* who)
{
    if(who->instance && (who->secondFlags&0x2000))changeActorFlag(who,0);
    else if(who->secondFlags&0x2000)who->secondFlags&=~0x2000;
}

// 0881f0fc
float animationFraction(State* state,Actor* who)
{
    Animation* node=firstAnimation(who->instance);
    while(node && node!=state->clip)node=node->next;
    if(!node){
        if(!state->clip)return float(frameCounter%31)/30.f;
        state->clip=0;
        return 1.f;
    }
    return state->clip->elapsed/state->clip->info->length;
}

// 0881f1b0
float actionRate(State* s,Actor* who)
{
    Rule* r=rule(s->id);
    ActionClip* clip=setForActor(r,who)->clips+s->index;
    float low=clip->low/127.f;
    float high=clip->high/127.f;
    float rate=(high-low)*(s->meter/255.f)+low;
    if(overrideRate && r->has(0x800))rate=.1f;
    return rate;
}

// 0881f274
bool activeProperty(State* s)
{
    return rule(s->code())->has(0x200);
}

// 0881f2bc
void resetPair(State* self,Actor* actor)
{
    clearObservedActor(self,actor);
    if(self->has(0x400))unlinkActors(self,actor,false);
    if(self->has(0x200)){
        Actor* target=self->target;
        if(target && target->isActor())unlinkActors(target->state(),target,false);
    }
}

// 0881f37c
void linkActors(State* self,Actor* who)
{
    Actor* partner=self->target;
    State* other=partner->state();
    if(other->has(0x400))unlinkActors(other,partner,false);
    if(self->has(0x400))unlinkActors(self,who,true);
    other->flags|=0x200;
    self->flags|=0x400;
    partner->paired=who;
    other->associate(partner,who,true);
    pairActors(who,partner);
}

// 0881f474
void unlinkActors(State* self,Actor* who,bool restart)
{
    Actor* partner=self->target;
    State* other=partner->state();
    other->flags&=~0x200;
    self->flags&=~0x400;
    partner->paired=0;
    if(rule(self->code())->mode(8))resetAction(self,0,who,true);
    if(restart){
        Byte* defaults=actionTable->defaults;
        if(other->id!=defaults[0])resetAction(other,0,partner,true);
    }
}

// 0881f588
bool canPairActors(State* self,Actor* who,Actor* partner)
{
    if(self->has(0x200))return false;
    State* other=partner->state();
    if(partner->terminal())return false;
    if(who->paired || (partner->paired && partner->paired!=who))return false;
    if(other->has(0x200) && other->target!=who)return false;
    if(rule(other->code())->has(0x100))return false;
    return true;
}

// 0881f6cc
void resetAction(State* self,int index,Actor* actor,bool animate)
{
    clearObservedActor(self,actor);
    Byte* defaults=actionTable->defaults;
    int code=defaults[index];
    if(self->code()!=code){
        prepareAction(self,actor,0);
        self->change(Byte(code),actor,0,animate,0,true);
        self->restart();
    }
}

// 0881f9f0
bool linkedActor(State* s,Actor* who)
{
    for(U i=0;i<U(s->last-s->first);++i)if(who==s->first[i])return true;
    return false;
}

// 0881fa70
bool outsideClip(State* s,Actor* who)
{
    if(!s->clip)return true;
    ActionClip* clip=setForActor(rule(s->code()),who)->clips+s->index;
    int fraction=int(animationFraction(s,who)*100.f);
    if(fraction>=clip->start && fraction<=clip->end)return false;
    return true;
}

// 0881fee4
void stopAnimation(State*,Actor* who)
{
    Animation* a=firstAnimation(who->instance);
    while(a){
        if(!inactive(a) && a->index==170){
            a->speed=-1000.f;
            break;
        }
        a=a->next;
    }
}
}
}
