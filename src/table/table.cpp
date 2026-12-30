#include "types.hpp"
#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void* reserveArray(U);
}
namespace clean_table {
using namespace clean_heap;
extern "C" {
Entry* retainEntry(Entry* value){++value->references;return value;}

// 08b3e150. Keep the two append paths distinct, including the retain order.
int appendRetained(Table* table,Entry* entry)
{
    if(table->count<table->capacity){
        table->elements[table->count++]=entry;
        retainEntry(entry);
        return table->count-1;
    }
    unsigned bytes=(table->capacity+16)*sizeof(Entry*);
    Entry** entries=table->elements
        ?static_cast<Entry**>(trimImage(&mainHeap,table->elements,bytes,1))
        :static_cast<Entry**>(reserveArray(bytes));
    if(!entries)return -1;
    table->elements=entries;
    table->capacity+=16;
    table->elements[table->count++]=entry;
    retainEntry(entry);
    return table->count-1;
}
}
}

