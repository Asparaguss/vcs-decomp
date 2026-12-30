#include "bank.hpp"
namespace clean_labels {
extern "C" {
extern Half labelFallback[25];
void resetMessageQueue();

void releaseLabelIndex(Index* index)
{
    if(index->entries){
        freeArray(reinterpret_cast<Byte*>(index->entries));
        index->entries=0;
    }
    index->count=0;
}
void bindIndex(Index* index,Byte* base)
{
    Key* entry=index->entries;
    for(U i=0;i<index->count;++i,++entry)
        entry->text=reinterpret_cast<Half*>(base+reinterpret_cast<U>(entry->text));
}
void readLabelStrings(Strings* self,U bytes,Stream* file,U* position)
{
    self->count=bytes/sizeof(Half);
    self->data=static_cast<Half*>(reserveArray(self->count*sizeof(Half)));
    U i;
    char b;
    for(i=0;i<bytes;++i){
        readLabelBytes(file,&b,1);
        reinterpret_cast<char*>(self->data)[i]=b;
        ++*position;
    }
}
void releaseStrings(Strings* self)
{
    if(self->data){
        freeArray(reinterpret_cast<Byte*>(self->data));
        self->data=0;
    }
    self->count=0;
}
void readLabelLocations(Locations* self,U bytes,Stream* file,U* position,U /* caller limit */)
{
    U n=bytes/sizeof(Location);
    U offset;
    Half i,j;
    for(i=0;i<n;++i){
        for(j=0;j<8;++j){
            char b;
            readLabelBytes(file,&b,1);
            self->rows[i].name[j]=b;
            ++*position;
        }
        for(j=0;j<4;++j){
            readLabelBytes(file,reinterpret_cast<char*>(&offset)+j,1);
            ++*position;
        }
        self->rows[i].offset=offset;
    }
    self->count=n;
}
LabelService* initLabelService(LabelService* self)
{
    self->primary.index.entries=0;
    self->primary.index.count=0;
    self->primary.strings.data=0;
    self->primary.strings.count=0;
    self->secondary.index.entries=0;
    self->secondary.index.count=0;
    self->secondary.strings.data=0;
    self->secondary.strings.count=0;
    self->locations.count=0;
    self->language='e';
    self->loaded=0;
    self->allowSecondary=0;
    self->active=0;
    Half i;
    for(i=0;i<8;++i)self->bankName[i]=0;
    for(i=0;i<25;++i)labelFallback[i]=0;
    return self;
}
void readBankName(LabelService*,char* name,Stream* file,U* position)
{
    Half i;
    for(i=0;i<8u;++i){
        char b;
        readLabelBytes(file,&b,1);
        name[i]=b;
        ++*position;
    }
}
bool labelActive(LabelService* self)
{
    return self->active!=0;
}
void clearLabels(LabelService* self)
{
    self->active=0;
    resetMessageQueue();
    releaseLabelIndex(&self->primary.index);
    releaseStrings(&self->primary.strings);
    releaseLabelIndex(&self->secondary.index);
    releaseStrings(&self->secondary.strings);
    self->loaded=0;
    for(Half i=0;i<8;++i)self->bankName[i]=0;
}
const Half* resolveLabel(LabelService* self,const char* name)
{
    bool found=false;
    const Half* result=lookupLabel(&self->primary.index,name,&found);
    if(!found && self->allowSecondary && self->loaded)
        result=lookupLabel(&self->secondary.index,name,&found);
    return result;
}
}
}
