#include "world_owner.hpp"
namespace clean_world_owner {
template<class T> inline void fill(T* first,T* end,const T& key){
    while(first!=end)*first++=key;
}
extern "C" void resetSelected(World* w){
    fill(w->selectedIndices,w->selectedIndices+8,short(-1));
    w->selectedCount=0;
}
extern "C" Kind worldArrayCategory(){const Kind& kind=Kind();return kind;}
inline Handle::~Handle(){
    Listener* listener=p;
    if(listener && !--listener->count)freeObject(reinterpret_cast<Byte*>(listener));
}
inline void subscribe(Heap& heap,const Handle& handle){
    if(heap.listeners.end!=heap.listeners.limit){
        new(heap.listeners.end) Handle(handle);
        ++heap.listeners.end;
    }else{
        Array<Handle>* entries=&heap.listeners;
        const Kind& kind=Kind();
        growListeners(entries,heap.listeners.end,handle,kind,1,1);
    }
    if(heap.active)handle.p->notify(0);
}
inline Handle registerWorldListener(World* w,const Callback& callback){
    Callback copy=callback;
    Listener* p=0;
    ListenerRecord* listener=static_cast<ListenerRecord*>(reserveObject(sizeof(ListenerRecord)));
    if(listener){
        initWorldListener(listener,&copy,w);
        p=listener;
    }
    return Handle(p);
}
extern "C" World* constructWorld(World* w){
    w->methods=vtable_08ba956c;
    w->textureBytes=0;
    w->regionBytes=0;
    w->table=0;
    w->region=0;
    initArray(w->slots,3,sizeof(Primary),initPrimary);
    initArray(w->groups,3,sizeof(Secondary),initSecondary);
    w->selected=0;
    w->pendingIO=0;
    w->reload=0;
    w->cancel=0;
    w->ticket=0;
    initArray(w->hooks,32,sizeof(Hook),initHook);
    w->capacity=8192;
    fill(w->options,w->options+100,0u);
    w->queued=0;
    resetSelected(w);
    w->primary=w->slots;
    w->outgoing=w->slots+1;
    w->incoming=w->slots+2;
    w->alternate=w->groups;
    w->outgoingAlt=w->groups+1;
    w->incomingAlt=w->groups+2;
    {
        Callback method={slotCallbackShift,slotCallbackCode};
        subscribe(static_cast<Heap&>(clean_slots::sceneHeap),registerWorldListener(w,method));
    }
    w->vertices=reserveArray(0x3000);
    return w;
}
}
