#include "empire_storage.hpp"
using namespace clean_empire;

extern "C" void growHudItems(List* list,Item* pos,const Item& entry,const Kind&,U n,bool atEnd){
    U old=itemCount(list);
    U count=old+maxCount(U(old),n);
    Item* fresh=reserveItems(count);
    Item* p=cloneRange(list->first,pos,fresh,Kind());
    if(n==1){
        construct(p,entry);
        ++p;
    }else p=fill(p,n,entry,Kind());
    if(!atEnd)p=cloneRange(pos,list->end,p,Kind());
    destroyRange(list->first,list->end);
    if(list->first)releaseBytes(reinterpret_cast<Byte*>(list->first));
    Item* limit=fresh+count;
    list->first=fresh;
    list->end=p;
    list->limit=limit;
}
