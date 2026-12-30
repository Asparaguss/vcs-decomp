#include "members.hpp"
namespace clean_membership {
extern "C" {
int promote(Group*,Member*);
int groupContains(Group*,Member*);
int groupActive(Group*,Member*);
int groupCount(Group*);
int listContains(Member*,List*);
int registered(Registry*,Member*);
int promoteInList(Member*,Group*,List*);
int removeFromList(Member*,Group*,List*);
int queryList(Member*,Group*,List*);
int activeInList(Member*,Group*,List*);

int groupCount(Group* g){
    return g->active.count()+g->waiting.count();
}

int groupContains(Group* g,Member* p){
    int n=g->waiting.count();
    for(int i=0;i<n;++i)if(p==g->waiting.first[i])return 1;
    n=g->active.count();
    for(int j=0;j<n;++j)if(p==g->active.first[j])return 1;
    return 0;
}

int promoteRegistered(Registry* self,Member* p,Group* g){
    if(!g)return 0;
    if(g->description->type!=3)return 0;
    if(!registered(self,p))return 0;
    switch(g->description->category){
    case 1:return promoteInList(p,g,&self->lists[0]);
    case 0:return promoteInList(p,g,&self->lists[1]);
    case 2:return promoteInList(p,g,&self->lists[2]);
    case 3:return promoteInList(p,g,&self->lists[3]);
    case 4:return promoteInList(p,g,&self->lists[4]);
    case 5:return promoteInList(p,g,&self->lists[5]);
    }
    return 0;
}

int detachRegistered(Registry* self,Member* p,Group* g){
    if(!g)return 0;
    if(g->description->type!=3)return 0;
    if(!registered(self,p))return 0;
    switch(g->description->category){
    case 1:return removeFromList(p,g,&self->lists[0]);
    case 0:return removeFromList(p,g,&self->lists[1]);
    case 2:return removeFromList(p,g,&self->lists[2]);
    case 3:return removeFromList(p,g,&self->lists[3]);
    case 4:return removeFromList(p,g,&self->lists[4]);
    case 5:return removeFromList(p,g,&self->lists[5]);
    }
    return 0;
}

int queryRegistered(Registry* self,Member* p,Group* g){
    if(!g)return 0;
    if(g->description->type!=3)return 0;
    if(!registered(self,p))return 0;
    switch(g->description->category){
    case 1:return queryList(p,g,&self->lists[0]);
    case 0:return queryList(p,g,&self->lists[1]);
    case 2:return queryList(p,g,&self->lists[2]);
    case 3:return queryList(p,g,&self->lists[3]);
    case 4:return queryList(p,g,&self->lists[4]);
    case 5:return queryList(p,g,&self->lists[5]);
    }
    return 0;
}

int activeRegistered(Registry* self,Member* p,Group* g){
    if(!g)return 0;
    if(g->description->type!=3)return 0;
    if(!registered(self,p))return 0;
    switch(g->description->category){
    case 1:return activeInList(p,g,&self->lists[0]);
    case 0:return activeInList(p,g,&self->lists[1]);
    case 2:return activeInList(p,g,&self->lists[2]);
    case 3:return activeInList(p,g,&self->lists[3]);
    case 4:return activeInList(p,g,&self->lists[4]);
    case 5:return activeInList(p,g,&self->lists[5]);
    }
    return 0;
}
}
}
