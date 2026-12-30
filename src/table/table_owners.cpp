#include "types.hpp"
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void freeObject(Byte*);
extern "C" void freeArray(Byte*);
}
namespace clean_table {
using namespace clean_heap;
// The guest checks these two fields. Neither guard changes the following
// operation. There is no observed decrement of the old owner's count.
static inline void previousReference(Owner*){}
static inline void checkAttachment(Attachment*){}
extern "C" {
Entry* changeEntryOwner(Entry*,Owner*);

// 08b3df9c
Entry* createEntry()
{
    Entry* entry=static_cast<Entry*>(reserveObject(sizeof(Entry)));
    entry->references=1;
    entry->owner=0;
    entry->tint.r=entry->tint.g=entry->tint.b=entry->tint.a=255;
    entry->attachment=0;
    return entry;
}
// 08b3dfdc
int releaseEntry(Entry* entry)
{
    if(--entry->references==0){
        if(entry->attachment){
            if(entry->attachment->flags)checkAttachment(entry->attachment);
            freeObject(reinterpret_cast<Byte*>(entry->attachment));
        }
        changeEntryOwner(entry,0);
        freeObject(reinterpret_cast<Byte*>(entry));
    }
    return 1;
}
Entry* setEntryTint(Entry* entry,const Tint* tint)
{
    entry->tint=*tint;
    return entry;
}
Entry* changeEntryOwner(Entry* entry,Owner* owner)
{
    if(owner)++owner->references;
    if(entry->owner)previousReference(entry->owner);
    entry->owner=owner;
    return entry;
}
U entryValue(const Entry* entry)
{
    return entry->attachment?entry->attachment->result:0;
}
Table* clearTable(Table* table)
{
    if(table->elements){
        for(int i=0;i<table->count;++i){
            releaseEntry(table->elements[i]);
            table->elements[i]=0;
        }
        freeArray(reinterpret_cast<Byte*>(table->elements));
        table->elements=0;
    }
    table->capacity=0;
    table->count=0;
    return table;
}
Table* startTable(Table* table)
{
    table->capacity=0;
    table->elements=0;
    table->count=0;
    return table;
}
}
}

