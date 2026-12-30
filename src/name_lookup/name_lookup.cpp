#include "name_lookup.hpp"
extern "C" U nameKey(const char* name){
    U key=~0u;
    for(;*name;++name){
        char c=*name;
        if((characterFlags+1)[c]&2)key=(key>>8)^nameCrcTable[((c-32)^key)&255];
        else key=(key>>8)^nameCrcTable[(c^key)&255];
    }
    return key;
}
extern "C" Model* findModelByName(const char* name,int* index){
    U key=nameKey(name);
    for(int i=0;i<modelCount;++i){
        Model* m=models[i];
        if(m && m->key==key){
            if(index)*index=i;
            return m;
        }
    }
    return 0;
}
