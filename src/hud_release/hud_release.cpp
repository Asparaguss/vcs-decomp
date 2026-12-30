#include "../empire_controls/access.hpp"
using namespace clean_empire;

static inline Item* shiftHudRange(Item* first,Item* last,Item* dest,const Kind&){
    return shiftRange(first,last,dest,Kind());
}

static inline void removeItem(Panel* view,Item* p){
    if(p+1!=view->items.end)shiftHudRange(p+1,view->items.end,p,Kind());
    --view->items.end;
    if(view->items.end)drop(&view->items.end->text);
}

// The caller supplies an existing item id.
extern "C" void eraseHudItem(Hud* h,U id){
    Cursor c=findHudItem(h,id);
    Panel* view=panel(h,c.panel);
    removeItem(view,c.item);
}

static inline void removePrefix(Panel* view,Item* end){
    Item* finish=shiftHudRange(end,view->items.end,view->items.first,Kind());
    destroyRange(finish,view->items.end);
    view->items.end=finish;
}

extern "C" void clearHudItems(Hud* h,U index){
    Panel* view=panel(h,index);
    removePrefix(view,view->items.end);
}
