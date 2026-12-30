#include "bank.hpp"
namespace clean_labels {
extern "C" {
extern Half labelFallback[25];
extern const char emptyLabel[1];
int compareLabelKey(const char*,const char*);
int formatPath(char*,const char*,...);
Key* searchLabel(Index*,const char*,Key*,short,short);

const Half* lookupLabel(Index* index,const char* name,bool* found)
{
    Key* entry=searchLabel(index,name,index->entries,0,index->count-1);
    const Half* result;
    if(!entry){
        *found=false;
        char missing[25];
        formatPath(missing,emptyLabel);
        Half i;
        for(i=0;i<25;++i)labelFallback[i]=missing[i];
        result=labelFallback;
    }else{
        *found=true;
        result=entry->text;
    }
    return result;
}
Key* searchLabel(Index* index,const char* name,Key* entries,short first,short last)
{
    Half mid;
    int order;
    if(first<=last){
        mid=(first+last)/2;
        order=compareLabelKey(name,entries[mid].name);
        if(order==0)return entries+mid;
        if(order<0)return searchLabel(index,name,entries,first,mid-1);
        if(order>0)return searchLabel(index,name,entries,mid+1,last);
    }else{
        return 0;
    }
    return 0;
}
}
}
