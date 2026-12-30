#include "pending_rules.hpp"
namespace clean_queue {
inline int allowed(Byte a,Byte b){return testRule(a,b);}
inline void validRule(World* w,const Rule* pos,U& valid,U submit,U any){
    Byte selector=pos->selector;
    if(selector==any)valid=submit;
    else {
        U flag=selector&128;
        Byte expected=pos->expected;
        if(flag){
            U result=allowed(expected,selector&127);
            valid=result;
        }else if(expected==w->options[selector])valid=submit;
    }
}
extern "C" void queueGroups(World* w){
    worldMarker(w);
    Image* image=static_cast<Primary*>(w->incoming)->records[0];
    U first=reinterpret_cast<U>(image->rules);
    U cursor=first+sizeof(Rule)*image->count;
    // The final decrement is speculative. Keep it in the PSP address domain
    // and only form a pointer when the old cursor was above the first rule.
    U old;
    if((old=cursor,cursor-=sizeof(Rule),old!=first)){
        U any=255;
        U submit=1;
        do{
            U valid=0;
            validRule(w,reinterpret_cast<const Rule*>(cursor),valid,submit,any);
            if(valid){
                Directory* table=w->table;
                U n=static_cast<volatile World*>(w)->queued;
                w->jobs[n].kind=submit;
                w->jobs[n].row=table->grid[0].first+reinterpret_cast<const volatile Rule*>(cursor)->index;
                w->queued=n+1;
            }
        }while((old=cursor,cursor-=sizeof(Rule),old!=first));
    }
    worldMarker(w);
}
}
