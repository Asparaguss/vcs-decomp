#include "timer_slots.hpp"
namespace clean_clients {
extern "C" void displayTimer(Timer* t){
    int seconds=*reinterpret_cast<int*>(scriptBuffer+t->offset)/1000;
    int minutes=seconds/60;
    int rest=seconds%60;
    formatPath(t->text,timerFormat,minutes%100,rest);
}
extern "C" void displayTimers(Client* self){
    if(escapeStreamLock)return;
    if(readByte_089babac(reinterpret_cast<const Byte*>(display()))){
        self->active=0;
        Half i=0;
        Timer* p=self->timers;
        for(;i<1;i++,++p){
            p->active=0;
            if(p->offset){displayTimer(p);p->active=1;self->active=1;}
        }
        i=0;
        Counter* q=self->counters;
        for(;i<3;i++,++q){
            q->active=0;
            if(q->offset){displayCounter(q);q->active=1;self->active=1;}
        }
    }
}
extern "C" void updateClient_08aa3b90(Client* self){
    if(!self->paused){
        Half i=0;
        Timer* p=self->timers;
        for(;i<1;++i,++p)advanceTimer(p);
    }
}
extern "C" void addTimer(Client* self,U offset,const char* label,Byte countdown){
    // The initial stock pass has no side effects.
    Half i;
    for(i=0;i<1;++i){}
    i=0;
    Timer* p=self->timers;
    for(;i<1;i++,++p){
        if(!p->offset){
            p->offset=offset;
            p->countdown=countdown;
            p->flash=0;
            if(timerAlpha==255 && timerRed==255 && timerGreen==255 && timerBlue==255){
                Colour tmp;
                p->colour=*radarTint(&tmp,244,225,91,255);
            }else{
                p->colour.b=timerBlue;
                p->colour.r=timerRed;
                p->colour.g=timerGreen;
                timerAlpha=timerRed=timerGreen=timerBlue=255;
            }
            if(label)copyPath(p->label,label,10);
            else p->label[0]=0;
            return;
        }
    }
}
extern "C" void removeTimer(Client* self,U offset){
    for(Half i=0;i<1;++i){
        Timer& t=self->timers[i];
        if(t.offset==offset){
            t.offset=0;
            t.label[0]=0;
            t.active=0;
            t.countdown=1;
            t.flash=0;
        }
    }
}
extern "C" void removeCounter(Client* self,U offset){
    for(Half i=0;i<3;++i){
        if(self->counters[i].offset==offset){
            self->counters[i].offset=0;
            self->counters[i].label[0]=0;
            self->counters[i].extra[0]=0;
            self->counters[i].type=0;
            self->counters[i].active=0;
            self->counters[i].money=0;
            self->counters[i].extraType=0;
        }
    }
}
extern "C" void setCounterMoney(Client* self,U offset,Byte on){
    Half i=0;
    Counter* c=self->counters;
    for(;i<3;++i,++c)if(c->offset==offset){
        c->money=on;
        return;
    }
}
extern "C" void addCounter(Client* self,U offset,Half type,const char* label,Half index,U max,const char* extra,Half kind){
    // The empty pass does not validate index or reject a duplicate offset.
    Half i;
    for(i=0;i<3;++i){}
    Counter& c=self->counters[index];
    if(!c.offset){
        c.offset=offset;
        c.maximum=max;
        if(label)copyPath(c.label,label,10);
        else c.label[0]=0;
        if(extra)copyPath(c.extra,extra,10);
        else c.extra[0]=0;
        c.extraType=kind;
        c.type=type;
        c.money=0;
        if(timerAlpha==255 && timerRed==255 && timerGreen==255 && timerBlue==255){
            Colour a={0,0,0,157};
            c.colour=a;
        }else{
            c.colour.b=timerBlue;
            c.colour.r=timerRed;
            c.colour.g=timerGreen;
            timerAlpha=timerRed=timerGreen=timerBlue=255;
        }
        if(shadeAlpha==255 && shadeRed==255 && shadeGreen==255 && shadeBlue==255){
            Colour b={0,0,0,81};
            c.shade=b;
        }else{
            c.shade.b=shadeBlue;
            c.shade.r=shadeRed;
            c.shade.g=shadeGreen;
            shadeAlpha=shadeRed=shadeGreen=shadeBlue=255;
        }
    }
}
}
