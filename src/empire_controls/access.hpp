#ifndef VCS_EMPIRE_ACCESS_HPP
#define VCS_EMPIRE_ACCESS_HPP
#include "../empire_storage/empire_storage.hpp"
namespace clean_empire {
extern "C" {
extern char vectorError[7];
U allocationMessage(const char*);
void abortRuntime();
void drawHudPanel(Hud*,Panel*);
}
struct Cursor {Item* item;U panel;};
extern "C" Cursor findHudItem(Hud*,U);
static inline U panelCount(const Hud* hud){return hud->end-hud->first;}
static inline void badPanel(const char* reason){allocationMessage(reason);abortRuntime();}
static inline Panel*& panel(Hud* h,U index){
    if(index>=panelCount(h))badPanel(vectorError);
    return h->first[index];
}
static inline void append(List* list,const Item& entry){
    if(list->end!=list->limit){
        construct(list->end,entry);
        ++list->end;
    }else growHudItems(list,list->end,entry,Kind(),1,true);
}

struct DestroyKind {};
static inline void discard(Item* first,Item* last,const DestroyKind&){
    for(;first!=last;++first)if(first)drop(&first->text);
}
static inline Item* shiftRange(Item* first,Item* last,Item* where,const Kind&){
    for(int count=last-first;count>0;++first,--count,++where)*where=*first;
    return where;
}
static inline Item* shift(Item* first,Item* last,Item* where,const Kind&){
    const Kind& tag=Kind();
    return shiftRange(first,last,where,tag);
}
static inline void eraseRange(List* list,Item* first,Item* last){
    Item* finish=shift(last,list->end,first,Kind());
    discard(finish,list->end,DestroyKind());
    list->end=finish;
}
static inline void clearItems(List* list){
    eraseRange(list,list->first,list->end);
}

}
#endif
