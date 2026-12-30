#include "../actions_core/actions.hpp"
namespace clean_transition {struct Control {unsigned opaque;};}
namespace clean_actions {
extern "C" {
    extern Byte escapeStreamLock;
    extern clean_transition::Control service_08bb3bb8;
    void actionSound(clean_transition::Control*,U,Half,float,float);
    U randomWord();
    float randomFraction();
static inline bool controlledActor(Actor* a){return (a->flags&14)==14;}
// 0881fb44
void followAction(State* self,Actor* who,int action,int weapon,Byte hit)
{
    Set* set=setForWeapon(rule(action),weapon);
    if(!set->follow)return;
    int count=set->follow;
    int matches=0;
    int i;
    for(i=0;i<count;++i)
        if((set->events[i].flags&1)==hit)++matches;
    if(!matches)return;
    if(hit){
        // Preserve the separate target test and the subsequent native pointer reads.
        if(static_cast<volatile State*>(self)->target && self->target->isActor()
            && rule(self->target->state()->code())->has(8)){
            actionSound(&service_08bb3bb8,who->soundHandle,228,3.f,1.f);
            return;
        }
        if(escapeStreamLock && controlledActor(who) && rule(self->code())->has(8)){
            actionSound(&service_08bb3bb8,who->soundHandle,228,3.f,1.f);
            return;
        }
    }
    // The upper multiplier is count minus one. The second RNG call still
    // advances the sequence if the clip has not reached the trigger.
    int limit=matches-1;
    int selected=int(((long long)randomWord()*limit)>>31);
    for(i=0;i<count;++i){
        if((set->events[i].flags&1)==hit){
            if(!selected){
                randomFraction();
                if(hit){
                    actionSound(&service_08bb3bb8,who->soundHandle,set->events[i].sound,3.f,1.f);
                }else if(self->clip){
                    float phase=self->clip->elapsed/self->clip->info->length;
                    if(Byte(int(phase*255.f))>=set->events[i].trigger){
                        actionSound(&service_08bb3bb8,who->soundHandle,set->events[i].sound,3.f,1.f);
                        self->flags|=0x8000;
                    }
                }
                break;
            }
            --selected;
        }
    }
}
}
}
