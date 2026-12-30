#include "../script_state/script_state.hpp"
namespace clean_script_stack {
using namespace clean_script_state;
struct KeyHeader { String prefix; U hash,length; };
}
namespace clean_script_tables {
using namespace clean_script_state;
struct Node { Value key,value; Node* next; };
struct Associative: Table {
    Value* list;
    Node *nodes,*free;
    U reservedWord;
    int length;
};
typedef clean_script_stack::KeyHeader Name;
typedef char Verified[sizeof(Associative)==32 && sizeof(Node)==20 && sizeof(Name)==16?1:-1];
static inline Associative* slots(Table* table){return static_cast<Associative*>(table);}
static inline int nodeCount(Table* table){return 1<<reinterpret_cast<const Byte*>(table)[7];}
extern "C" {
void* copyList(void*,const void*,U);
int sameScriptValue(const Value*,const Value*);
extern Value scriptNilValue;
int scriptIndexOf(Value*);
void chooseScriptSizes(int*,int,int*,int*);
void resizeScriptTable(State*,Table*,int,int);
Value* createScriptNode(State*,Table*,Value*);
extern const Byte scriptLogTable[255];

// The table covers bytes 1 through 255. Zero has no high bit.
int scriptFloorLog(U value)
{
    if(value>=65536u){
        if(value>=16777216u)return scriptLogTable[((value>>24)&255u)-1]+24;
        return scriptLogTable[((value>>16)&255u)-1]+16;
    }
    if(value>=256u)return scriptLogTable[((value>>8)&255u)-1]+8;
    if(value)return scriptLogTable[((value)&255u)-1];
    return -1;
}

// The stored hash uses the bit pattern after adding one in single precision.
Node* scriptNumberBucket(Table* table,float value)
{
    float sum=value+1;
    int raw;
    copyList(&raw,&sum,sizeof(raw));
    return slots(table)->nodes+U(raw)%((nodeCount(table)-1)|1);
}

// Tag 2 uses the pointer lane as an opaque address. It is never dereferenced.
Node* scriptMainBucket(Table* table,const Value* key)
{
    switch(key->type){
    case 1:return slots(table)->nodes+(key->data.bits&(nodeCount(table)-1));
    case 3:return scriptNumberBucket(table,key->data.number);
    case 2:return slots(table)->nodes+reinterpret_cast<U>(key->data.table)%((nodeCount(table)-1)|1);
    case 4:return slots(table)->nodes+(reinterpret_cast<const Name*>(key->data.bits)->hash&(nodeCount(table)-1));
    default:return slots(table)->nodes+key->data.bits%((nodeCount(table)-1)|1);
    }
}

// Count live keys by power of two, covering positive integer keys up to 2^24.
void countScriptTable(Associative* table,int* list,int* nodes)
{
    int bins[25];
    int total=0;
    int start=0;
    int i;
    for(i=0;i<=24;++i){
        int end=1<<i;
        if(end>table->length){
            end=table->length;
            if(start>=end)break;
        }
        bins[i]=0;
        for(;start<end;++start){
            if(table->list[start].type){
                ++bins[i];
                ++total;
            }
        }
    }
    for(;i<=24;++i)bins[i]=0;
    *list=total;
    start=nodeCount(table);
    while(start--){
        Node* node=table->nodes+start;
        if(node->value.type){
            int index=scriptIndexOf(&node->key);
            if(index>=0){
                ++bins[scriptFloorLog(index-1)+1];
                ++*list;
            }
            ++total;
        }
    }
    chooseScriptSizes(bins,total,list,nodes);
}

// The hash allocation exponent is the bit length of the requested node count.
void growScriptTable(State* state,Associative* table)
{
    int size;
    int nodes;
    countScriptTable(table,&size,&nodes);
    resizeScriptTable(state,table,size,scriptFloorLog(nodes)+1);
}

// The missing-key sentinel is distinct from an existing slot containing nil.
Value* findScriptObject(Table* table,const Value* key)
{
    if(!key->type)return &scriptNilValue;
    else{
        Node* p=scriptMainBucket(table,key);
        do{
            if(sameScriptValue(&p->key,key))return &p->value;
            p=p->next;
        }while(p);
        return &scriptNilValue;
    }
}

// The array is one-based. Other integer keys use numeric hashing.
Value* findScriptIndex(Table* input,int index)
{
    if(index>0 && index<=slots(input)->length)return &slots(input)->list[index-1];
    else{
        float v=float(index);
        Node* p=scriptNumberBucket(input,v);
        do{
            if(p->key.type==3 && p->key.data.number==v)return &p->value;
            p=p->next;
        }while(p);
        return &scriptNilValue;
    }
}

// Interned keys compare by address, including within a collision chain.
Value* findScriptName(Table* table,const Name* name)
{
    Node* p=slots(table)->nodes+(name->hash&(nodeCount(table)-1));
    do{
        if(p->key.type==4 && reinterpret_cast<const Name*>(p->key.data.bits)==name)return &p->value;
        p=p->next;
    }while(p);
    return &scriptNilValue;
}

// An existing nil slot belongs to the table and can be reused directly.
Value* insertScriptIndex(State* state,Table* table,int index)
{
    Value* result=findScriptIndex(table,index);
    if(result!=&scriptNilValue)return result;
    else{
        Value key;
        key.type=3;
        key.data.number=float(index);
        return createScriptNode(state,table,&key);
    }
}

// The VM owns the header, text and zero terminator as a single allocation.
Name* allocateScriptName(State* state,const char* text,U n,U hash)
{
    Name* result=static_cast<Name*>(reallocateVector(state,0,0,sizeof(Name)+n+1));
    result->length=n;
    result->hash=hash;
    result->prefix.flags=0;
    result->prefix.kind=4;
    reinterpret_cast<Byte*>(result)[6]=0;
    char* out=reinterpret_cast<char*>(result+1);
    copyList(out,text,n);
    out[n]=0;
    Global* g=state->memory;
    U bucket=hash&(g->nameCapacity-1);
    result->prefix.reserved=reinterpret_cast<U*>(g->names)[bucket];
    reinterpret_cast<U*>(g->names)[bucket]=reinterpret_cast<U>(result);
    ++g->usedNames;
    if(int(g->usedNames)>int(g->nameCapacity) && int(g->nameCapacity)<=1073741822)
        resizeScriptNames(state,int(g->nameCapacity)*2);
    return result;
}
}
}
