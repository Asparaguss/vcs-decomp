#include "../message_queue/message_queue.hpp"
extern "C" Half wideLength(const Half*);

namespace clean_hud_queue {
struct Line {
    const Half* format;
    Half duration;
    short position;
    Half length,priority;
    U expiry;
    Half style;
    int a,b,c,d,e,f;
};
struct Queue { Half width; Line lines[8]; };
typedef char validLayout[sizeof(Line)==44 && sizeof(Queue)==356 ? 1 : -1];

extern "C" void addHudLine(Queue* q,const Half* format,Half duration,Half priority,Half style)
{
    Half length=wideLength(format);
    short i=0;
    bool added=false;
    while(!added && i<8){
        if(!q->lines[i].format){
            q->lines[i].format=format;
            q->lines[i].duration=duration;
            q->lines[i].priority=priority;
            q->lines[i].style=style;
            q->lines[i].position=-(q->width+10);
            q->lines[i].expiry=D_08bb3b4c+duration;
            q->lines[i].length=length;
            q->lines[i].a=-1;
            q->lines[i].b=-1;
            q->lines[i].c=-1;
            q->lines[i].d=-1;
            q->lines[i].e=-1;
            q->lines[i].f=-1;
            added=true;
        }else if(q->lines[i].priority<priority){
            for(short j=7;j>i;--j)q->lines[j]=q->lines[j-1];
            q->lines[i].format=format;
            q->lines[i].duration=duration;
            q->lines[i].priority=priority;
            q->lines[i].style=style;
            q->lines[i].position=-(q->width+10);
            q->lines[i].expiry=D_08bb3b4c+duration;
            q->lines[i].length=length;
            q->lines[i].a=-1;
            q->lines[i].b=-1;
            q->lines[i].c=-1;
            q->lines[i].d=-1;
            q->lines[i].e=-1;
            q->lines[i].f=-1;
            added=true;
        }
        if(added && i==0){
            rememberLabel(q->lines[0].format,q->lines[0].a,q->lines[0].b,q->lines[0].c,
                          q->lines[0].d,q->lines[0].e,q->lines[0].f,0);
        }
        ++i;
    }
}
}
