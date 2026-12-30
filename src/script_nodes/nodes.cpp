// Lookup, insertion, iteration and resizing of script tables.
#include "nodes.hpp"
namespace clean_script_nodes {
extern "C" {
// Array entries come first in iteration order, then the hash nodes.
int scriptKeyPosition(State* state,Table* table,Value* key)
{
    int index;
    if(key->type==NilType)return -1;
    index=scriptIndexOf(key);
    if(0<=index && index<=mapping(table)->length)return index-1;
    else{
        const Value* value=findEntry(table,key);
        if(value==&scriptNilValue)scriptError(state,invalidKeyMessage);
        index=int((reinterpret_cast<const Byte*>(value)-reinterpret_cast<const Byte*>(&mapping(table)->nodes->value))/sizeof(Node));
        return index+mapping(table)->length;
    }
}
int nextScriptKey(State* state,Table* table,Value* key)
{
    int i=scriptKeyPosition(state,table,key);
    for(i++;i<mapping(table)->length;i++){
        if(mapping(table)->list[i].type!=NilType){
            {
                Value* to=key;
                to->type=NumberType;
                to->data.number=float(i+1);
            }
            {
                const Value* from=&mapping(table)->list[i];
                Value* to=key+1;
                to->type=from->type;
                to->data=from->data;
            }
            return 1;
        }
    }
    for(i-=mapping(table)->length;i<nodeCount(table);i++){
        if(mapping(table)->nodes[i].value.type!=NilType){
            {
                const Value* from=&mapping(table)->nodes[i].key;
                Value* to=key;
                to->type=from->type;
                to->data=from->data;
            }
            {
                const Value* from=&mapping(table)->nodes[i].value;
                Value* to=key+1;
                to->type=from->type;
                to->data=from->data;
            }
            return 1;
        }
    }
    return 0;
}
// Tables without nodes share one empty node, which lives in the interpreter's memory record.
void allocateScriptNodes(State* state,Mapping* table,int exponent)
{
    int i;
    int count=1<<exponent;
    if(exponent>LargestExponent)scriptError(state,tableLimitMessage);
    if(exponent==0)table->nodes=reinterpret_cast<Node*>(state->memory->values);
    else{
        table->nodes=static_cast<Node*>(reallocateVector(state,0,0,count*sizeof(Node)));
        for(i=0;i<count;i++){
            table->nodes[i].next=0;
            table->nodes[i].key.type=NilType;
            table->nodes[i].value.type=NilType;
        }
    }
    table->exponent=Byte(exponent);
    table->free=&table->nodes[count-1];
}
void resizeScriptTable(State* state,Table* table,int length,int exponent)
{
    int i;
    int oldLength=mapping(table)->length;
    int oldExponent=mapping(table)->exponent;
    Node* old;
    Node saved[1];
    if(oldExponent)old=mapping(table)->nodes;
    else{
        // The shared empty node may hold a new key here. Keep a copy and leave it empty for other tables.
        saved[0]=mapping(table)->nodes[0];
        old=saved;
        reinterpret_cast<Node*>(state->memory->values)->key.type=NilType;
        reinterpret_cast<Node*>(state->memory->values)->value.type=NilType;
    }
    if(length>oldLength)resizeScriptList(state,table,length);
    allocateScriptNodes(state,mapping(table),exponent);
    if(length<oldLength){
        mapping(table)->length=length;
        for(i=length;i<oldLength;i++){
            if(mapping(table)->list[i].type!=NilType){
                const Value* from=&mapping(table)->list[i];
                Value* to=insertScriptIndex(state,table,i+1);
                to->type=from->type;
                to->data=from->data;
            }
        }
        mapping(table)->list=static_cast<Value*>(reallocateVector(state,mapping(table)->list,oldLength*sizeof(Value),length*sizeof(Value)));
    }
    for(i=(1<<oldExponent)-1;i>=0;i--){
        Node* node=old+i;
        if(node->value.type!=NilType){
            const Value* from=&node->value;
            Value* to=addEntry(state,table,&node->key);
            to->type=from->type;
            to->data=from->data;
        }
    }
    if(oldExponent)reallocateVector(state,old,(1<<oldExponent)*sizeof(Node),0);
}
Table* newScriptTable(State* state,int length,int exponent)
{
    Table* table=static_cast<Table*>(reallocateVector(state,0,0,sizeof(Mapping)));
    linkScriptObject(state,table,TableType);
    table->link=state->memory->types.data.table;
    mapping(table)->absent=Byte(~0);
    mapping(table)->list=0;
    mapping(table)->length=0;
    mapping(table)->exponent=0;
    mapping(table)->nodes=0;
    resizeScriptList(state,table,length);
    allocateScriptNodes(state,mapping(table),exponent);
    return table;
}
// A key that occupies another key's main position moves to the next free node.
Value* createScriptNode(State* state,Table* table,Value* key)
{
    Value* value;
    Node* node=scriptMainBucket(table,key);
    if(node->value.type!=NilType){
        Node* other=scriptMainBucket(table,&node->key);
        Node* free=mapping(table)->free;
        if(other!=node){
            while(other->next!=node)other=other->next;
            other->next=free;
            *free=*node;
            node->next=0;
            node->value.type=NilType;
        }else{
            free->next=node->next;
            node->next=free;
            node=free;
        }
    }
    {
        const Value* from=key;
        Value* to=&node->key;
        to->type=from->type;
        to->data=from->data;
    }
    for(;;){
        if(mapping(table)->free->key.type==NilType)return &node->value;
        else if(mapping(table)->free==mapping(table)->nodes)break;
        else mapping(table)->free=mapping(table)->free-1;
    }
    {
        Value* to=&node->value;
        to->type=BooleanType;
        to->data.bits=0;
    }
    growScriptTable(state,static_cast<Associative*>(table));
    value=findEntry(table,key);
    value->type=NilType;
    return value;
}
Constant* lookupConstant(void* table,Constant* key)
{
    switch(key->type){
    case TextType:return reinterpret_cast<Constant*>(findScriptName(static_cast<Table*>(table),static_cast<const Name*>(key->data.ref)));
    case NumberType:{
        int index=int(key->data.value);
        if(float(index)==key->data.value)return reinterpret_cast<Constant*>(findScriptIndex(static_cast<Table*>(table),index));
        // Other numbers are looked up as ordinary keys.
    }
    default:return reinterpret_cast<Constant*>(findScriptObject(static_cast<Table*>(table),reinterpret_cast<const Value*>(key)));
    }
}
Constant* insertConstant(void* state,void* table,Constant* key)
{
    Constant* value=lookupConstant(table,key);
    mapping(static_cast<Table*>(table))->absent=0;
    if(value!=reinterpret_cast<Constant*>(&scriptNilValue))return value;
    else{
        if(key->type==NilType)scriptError(state,nilIndexMessage);
        else if(key->type==NumberType && key->data.value!=key->data.value)scriptError(state,numberIndexMessage);
        return reinterpret_cast<Constant*>(createScriptNode(static_cast<State*>(state),static_cast<Table*>(table),reinterpret_cast<Value*>(key)));
    }
}
}
}
