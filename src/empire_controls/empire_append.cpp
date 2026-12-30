#include "access.hpp"
using namespace clean_empire;
extern "C" U addHudItem(Hud* h,U index,const Text& text,int x,int y,Byte kind,int l,int r){
    Panel* p=panel(h,index);
    Item item;
    item.id=h->nextId;
    ++h->nextId;
    item.text=text;
    item.x=x;
    item.y=y;
    item.kind=kind;
    item.width=l;
    item.height=r;
    append(&p->items,item);
    U id=item.id;
    drop(&item.text);
    return id;
}
extern "C" U addHudValues(Hud* h,U index,const Text& text,int x,int y,int n,int a,int b,int c,int d,int e,int f){
    Panel* p=panel(h,index);
    Item item;
    item.id=h->nextId;
    ++h->nextId;
    item.count=n;
    item.values[0]=a;
    item.values[1]=b;
    item.values[2]=c;
    item.values[3]=d;
    item.values[4]=e;
    item.values[5]=f;
    item.text=text;
    item.x=x;
    item.y=y;
    append(&p->items,item);
    U id=item.id;
    drop(&item.text);
    return id;
}
