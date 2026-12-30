#ifndef SCRIPT_NODES_HPP
#define SCRIPT_NODES_HPP
#include "../script_state/script_state.hpp"
#include "../emitter/emitter.hpp"
// Tables of the embedded interpreter. The design follows Lua 5.0
// (Copyright (C) 1994-2004 Tecgraf, PUC-Rio, MIT license). Names here are descriptive.
// KeyHeader, Node and Associative are the same types as in script_tables.cpp. Keep both definitions equal.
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
}
namespace clean_script_nodes {
using namespace clean_script_state;
using clean_script_emitter::Constant;
typedef clean_script_stack::KeyHeader Name;
enum { NilType=0,BooleanType=1,NumberType=3,TextType=4,TableType=5,LargestExponent=24 };
typedef clean_script_tables::Node Node;
typedef clean_script_tables::Associative Associative;
// The same object as Table and Associative, with names for the bytes that this unit changes.
// Keys one to length live in list. Other keys hash into nodes, whose count is a power of two.
struct Mapping {
    U next;
    Byte kind,marks,absent,exponent;
    Table* link;
    Value* list;
    Node *nodes,*free;
    U gray;
    int length;
};
typedef char MappingSizes[sizeof(Mapping)==32 && sizeof(Associative)==32 && sizeof(Node)==20?1:-1];
typedef char ConstantSize[sizeof(Constant)==sizeof(Value)?1:-1];
extern "C" {
extern Value scriptNilValue;
extern const char invalidKeyMessage[23],tableLimitMessage[15],nilIndexMessage[19],numberIndexMessage[19];
void scriptError(void*,const char*,...);
void linkScriptObject(State*,void*,int);
int scriptIndexOf(Value*);
Node* scriptMainBucket(Table*,const Value*);
Value* findScriptName(Table*,const Name*);
Value* findScriptIndex(Table*,int);
Value* findScriptObject(Table*,const Value*);
Value* insertScriptIndex(State*,Table*,int);
void growScriptTable(State*,Associative*);
void resizeScriptList(State*,Table*,int);
void resizeScriptTable(State*,Table*,int,int);
Value* createScriptNode(State*,Table*,Value*);
// Declared as in emitter/constants.cpp. Constant is that unit's view of a Value.
Constant* lookupConstant(void* table,Constant* key);
Constant* insertConstant(void* state,void* table,Constant* key);
}
static inline Mapping* mapping(Table* table){return reinterpret_cast<Mapping*>(table);}
static inline int nodeCount(Table* table){return 1<<mapping(table)->exponent;}
static inline Value* findEntry(Table* table,Value* key)
{
    return reinterpret_cast<Value*>(lookupConstant(table,reinterpret_cast<Constant*>(key)));
}
static inline Value* addEntry(State* state,Table* table,Value* key)
{
    return reinterpret_cast<Value*>(insertConstant(state,table,reinterpret_cast<Constant*>(key)));
}
}
#endif
