#include "bank.hpp"
namespace clean_labels {
extern "C" {
U encodeLabel(char*,U,const Half*);
Half mapLabelCharacter(Half,Byte);
Half* copyLabel(Half* start,const Half* src)
{
    Half* out=start;
    while(*src)*out++=*src++;
    *out=0;
    return start;
}
Half* mapLabel(Half* start,const Half* text,int)
{
    Half* out=start;
    const Half* src=text;
    while(*src){
        *out=mapLabelCharacter(*src,1);
        ++src;
        ++out;
    }
    *out=0;
    return start;
}
Half* unmapLabel(Half* start,const Half* text,int)
{
    Half* out=start;
    const Half* src=text;
    while(*src){
        *out=mapLabelCharacter(*src,0);
        ++src;
        ++out;
    }
    *out=0;
    return start;
}
void escapeLabel(Half* text)
{
    while(text && *text){
        if(*text=='^'||*text=='~')*text=0xff80;
        ++text;
    }
}
void stripLabel(Half* text)
{
    Half temp[256];
    copyLabel(temp,text);
    const Half* src=temp;
    int i=0;
    while(*src){
        if(*src=='~'){
            ++src;
            while(*src!='~')++src;
        }else text[i++]=*src;
        ++src;
    }
    text[i]=0;
}
void readLabelIndex(Index* index,U bytes,Stream* file,U* position)
{
    index->count=bytes/sizeof(Key);
    index->entries=static_cast<Key*>(reserveArray(index->count*sizeof(Key)));
    U i;
    char b;
    for(i=0;i<bytes;++i){
        readLabelBytes(file,&b,1);
        reinterpret_cast<char*>(index->entries)[i]=b;
        ++*position;
    }
}
char* lookupNarrowLabel(LabelService* self,const char* key,char* out,U bytes)
{
    const Half* result=0;
    char* start=out;
    bool found=false;
    fillBytes(out,0,bytes);
    result=lookupLabel(&self->primary.index,key,&found);
    if(!found && self->allowSecondary && self->loaded)
        result=lookupLabel(&self->secondary.index,key,&found);
    if(result){
        Half* scratch=static_cast<Half*>(reserveArray(2*bytes));
        Half* mapped=mapLabel(scratch,result,0);
        U count=bytes+1;
        encodeLabel(out,count<<2,mapped);
        freeArray(reinterpret_cast<Byte*>(scratch));
        return start;
    }
    return 0;
}
bool hasLabel(LabelService* self,const char* key)
{
    bool found=false;
    lookupLabel(&self->primary.index,key,&found);
    if(!found && self->allowSecondary && self->loaded)
        lookupLabel(&self->secondary.index,key,&found);
    return found;
}
}
}
