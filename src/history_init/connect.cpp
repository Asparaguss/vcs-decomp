#include "history.hpp"
namespace clean_channels {
using clean_heap::U;
extern "C" {
void detachHistory(Group*,History*);
bool containsMember(Group*,Byte);
void resetSnapshots(History*);
void connectHistory(History* h,Group* group)
{
    if(group==h->group)return;
    bool same=false;
    Group* old=h->group;
    if(old){
        h->group=0;
        detachHistory(old,h);
        if(group && U(old->last-old->first)==U(group->last-group->first))same=true;
        for(U i=0;i<U(old->last-old->first);++i){
            Byte id=old->first[i].id;
            if(!group || !containsMember(group,id))same=false;
        }
    }
    if(!same)resetSnapshots(h);
    h->group=group;
}
}
}
