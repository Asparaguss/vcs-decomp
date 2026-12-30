#include "index.hpp"
namespace clean_index {
// Input names are NUL-terminated. Native code uses the signed byte as
// an index into the character table and folds only entries marked lowercase.
inline int upper(int c){
    if((characterFlags+1)[c]&2)return char(c-32);
    return c;
}
inline int different(const char* record,const char* name){
    int a,b;
    while((a=*record)!=0){
        b=*name;
        a=upper(a);
        b=upper(b);
        if(a!=b)return 1;
        ++record;
        ++name;
    }
    if(*name)return 1;
    return 0;
}
extern "C" int findArchiveEntry(Archive* archive,const char* name,U* sector,int* sectors){
    int i;
    for(i=0;i<archive->count;++i){
        if(!different(archive->records[i].name,name))goto found;
    }
    return -1;
found:
    *sectors=archive->records[i].sectors;
    *sector=archive->records[i].sector;
    return i;
}
extern "C" int openPath(Path* path,const char* name){
    // A recognized prefix returns 1 even if the channel opener returns zero.
    if(!comparePathPrefix(name,&hostLabel,5) || !comparePathPrefix(name,&discLabel,5) ||
       !comparePathPrefix(name,&prfatLabel,6) || !comparePathPrefix(name,&msLabel,3)){
        path->channel=openReadChannel(name);
        return 1;
    }
    return -1;
}
extern "C" int releasePath(Path* path){
    int result=0;
    U& channel=path->channel;
    closeChannel(channel);
    return result;
}
extern "C" int readPath(Path* path,void* data,U bytes){
    return readChannel(path->channel,data,bytes);
}
extern "C" Offset seekPath(Path* path,Offset offset,int mode){
    return seekImage(path->channel,U(offset),mode);
}
}
