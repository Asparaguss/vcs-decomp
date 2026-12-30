#ifndef SCRIPT_AUXILIARY_HPP
#define SCRIPT_AUXILIARY_HPP
#include "../script_state/script_state.hpp"
// Helper layer of the embedded interpreter. Its design follows Lua 5.0
// (Copyright (C) 1994-2004 Tecgraf, PUC-Rio, MIT license). Names here are descriptive.
namespace clean_math_scripts {
using clean_script_state::State;
// The same type as in script_math/callbacks.cpp, which passes such a table. Keep both definitions equal.
struct Method { const char* name; int (*run)(State*); };
}
namespace clean_script_auxiliary {
using namespace clean_script_state;
using clean_math_scripts::Method;
typedef int (*Callback)(State*);
typedef const char* (*ChunkReader)(State*,void*,U*);
enum { RegistryIndex=-10000,GlobalsIndex=-10001,CountTable=2,PieceLimit=10,PieceBytes=1024,ReadFailure=2 };
// Activation record filled by the inspection functions.
struct CallInfo {
    int event;
    const char *name,*nameKind,*kind,*source;
    int currentLine,captureCount,firstLine;
    char shortSource[60];
    int frame;
};
typedef char CallInfoSize[sizeof(CallInfo)==96?1:-1];
// Text pieces collect here first and move to the script stack when full.
struct TextBuffer {char* next;int pieces;State* state;char text[PieceBytes];};
struct TextChunk {const char* text;U bytes;};
struct FileSet {U reserved;void *input,*output,*error;};
extern "C" {
extern const char infoName[2],methodKind[7],selfMessage[30],unknownName[2],argumentMessage[30];
extern const char expectedMessage[20],whereFields[4],whereMessage[8],noPositionText[1],modeKey[7],weakKeys[2],readMessage[19],alertName[7],lineMessage[4];
extern FileSet* const standardFiles[];
int scriptTypeAt(State*,int);
const char* scriptTypeName(State*,int);
const char* pushScriptFormat(State*,const char*,...);
void pushScriptKey(State*,const char*,U);
void pushScriptName(State*,const char*);
void pushScriptNumber(State*,float);
void pushScriptTable(State*);
void pushScriptCallback(State*,Callback,int);
void copyScriptValue(State*,int);
void insertScriptValue(State*,int);
void removeScriptValue(State*,int);
void readScriptPair(State*,int);
void readScriptRaw(State*,int);
void readScriptIndex(State*,int,int);
void assignScriptPair(State*,int);
void assignScriptRaw(State*,int);
void assignScriptIndex(State*,int,int);
void scriptSetTop(State*,int);
int scriptArgumentCount(State*);
int pushScriptMetatable(State*,int);
int setScriptMetatable(State*,int);
void* scriptUserData(State*,int);
const char* scriptToText(State*,int);
U scriptTextLength(State*,int);
void joinScriptValues(State*,int);
void callScript(State*,int,int);
int callScriptProtected(State*,int,int,int);
int loadScript(State*,ChunkReader,void*,const char*);
int popScriptInteger(State*,int);
int findCallInfo(State*,int,CallInfo*);
int describeCall(State*,const char*,CallInfo*);
int scriptFormatError(State*,const char*,...);
int compareLabelKey(const char*,const char*);
U stringBytes(const char*);
void* copyImage(void*,const void*,U);
int* errorNumber();
const char* errorText(int);
int writeFormat(void*,const char*,...);
const char* readTextChunk(State*,void*,U*);
int loadScriptFile(State*,const char*);
int scriptArgumentError(State*,int,const char*);
}
static inline int absoluteIndex(State* state,int index)
{
    return index>0 || index<=RegistryIndex?index:scriptArgumentCount(state)+index+1;
}
static inline void popScript(State* state,int count){scriptSetTop(state,-count-1);}
}
#endif
