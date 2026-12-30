// Argument errors, metatables, library tables, counted tables and text buffers.
#include "auxiliary.hpp"
namespace clean_script_auxiliary {
extern "C" {
int scriptArgumentError(State* state,int argument,const char* message)
{
    CallInfo info;
    findCallInfo(state,0,&info);
    describeCall(state,infoName,&info);
    if(compareLabelKey(info.nameKind,methodKind)==0){
        argument--; // The receiver is not counted.
        if(argument==0)return scriptFormatError(state,selfMessage,info.name,message);
    }
    if(!info.name)info.name=unknownName;
    return scriptFormatError(state,argumentMessage,argument,info.name,message);
}
int scriptExpectedError(State* state,int argument,const char* expected)
{
    const char* message=pushScriptFormat(state,expectedMessage,expected,scriptTypeName(state,scriptTypeAt(state,argument)));
    return scriptArgumentError(state,argument,message);
}
void scriptTypeError(State* state,int argument,int type)
{
    scriptExpectedError(state,argument,scriptTypeName(state,type));
}
// Pushes the source position of an active call, or an empty text.
void pushScriptPosition(State* state,int level)
{
    CallInfo info;
    if(findCallInfo(state,level,&info)){
        describeCall(state,whereFields,&info);
        if(info.currentLine>0){
            pushScriptFormat(state,whereMessage,info.shortSource,info.currentLine);
            return;
        }
    }
    pushScriptKey(state,noPositionText,sizeof(noPositionText)-1);
}
int createNamedMetatable(State* state,const char* name)
{
    pushScriptName(state,name);
    readScriptRaw(state,RegistryIndex);
    if(scriptTypeAt(state,-1)!=0)return 0;
    popScript(state,1);
    pushScriptTable(state);
    pushScriptName(state,name);
    copyScriptValue(state,-2);
    assignScriptRaw(state,RegistryIndex);
    copyScriptValue(state,-1);
    pushScriptName(state,name);
    assignScriptRaw(state,RegistryIndex);
    return 1;
}
void pushNamedMetatable(State* state,const char* name)
{
    pushScriptName(state,name);
    readScriptRaw(state,RegistryIndex);
}
void* checkNamedData(State* state,int index,const char* name)
{
    if(!pushScriptMetatable(state,index))return 0;
    readScriptRaw(state,RegistryIndex);
    const char* found=scriptToText(state,-1);
    if(found && compareLabelKey(found,name)==0){
        popScript(state,1);
        return scriptUserData(state,index);
    }else{
        popScript(state,1);
        return 0;
    }
}
int pushMetatableField(State* state,int index,const char* name)
{
    if(!pushScriptMetatable(state,index))return 0;
    pushScriptName(state,name);
    readScriptRaw(state,-2);
    if(scriptTypeAt(state,-1)==0){
        popScript(state,2);
        return 0;
    }else{
        removeScriptValue(state,-2);
        return 1;
    }
}
int callMetatableField(State* state,int index,const char* name)
{
    index=absoluteIndex(state,index);
    if(!pushMetatableField(state,index,name))return 0;
    copyScriptValue(state,index);
    callScript(state,1,1);
    return 1;
}
// Adds callbacks that share the captured values on top of the stack.
void registerScriptLibrary(State* state,const char* library,const Method* entry,int captures)
{
    if(library){
        pushScriptName(state,library);
        readScriptPair(state,GlobalsIndex);
        if(scriptTypeAt(state,-1)==0){
            popScript(state,1);
            pushScriptTable(state);
            pushScriptName(state,library);
            copyScriptValue(state,-2);
            assignScriptPair(state,GlobalsIndex);
        }
        insertScriptValue(state,-(captures+1));
    }
    for(;entry->name;entry++){
        pushScriptName(state,entry->name);
        for(int i=0;i<captures;i++)copyScriptValue(state,-(captures+1));
        pushScriptCallback(state,entry->run,captures);
        assignScriptPair(state,-(captures+3));
    }
    popScript(state,captures);
}
// The registry keeps element counts in a table with weak keys.
void pushCountTable(State* state)
{
    readScriptIndex(state,RegistryIndex,CountTable);
    if(scriptTypeAt(state,-1)==0){
        popScript(state,1);
        pushScriptTable(state);
        copyScriptValue(state,-1);
        setScriptMetatable(state,-2);
        pushScriptKey(state,modeKey,sizeof(modeKey)-1);
        pushScriptKey(state,weakKeys,sizeof(weakKeys)-1);
        assignScriptRaw(state,-3);
        copyScriptValue(state,-1);
        assignScriptIndex(state,RegistryIndex,CountTable);
    }
}
void setElementCount(State* state,int table,int count)
{
    table=absoluteIndex(state,table);
    pushScriptKey(state,infoName,sizeof(infoName)-1);
    readScriptRaw(state,table);
    if(popScriptInteger(state,1)>=0){
        pushScriptKey(state,infoName,sizeof(infoName)-1);
        pushScriptNumber(state,float(count));
        assignScriptRaw(state,table);
    }else{
        pushCountTable(state);
        copyScriptValue(state,table);
        pushScriptNumber(state,float(count));
        assignScriptRaw(state,-3);
        popScript(state,1);
    }
}
int elementCount(State* state,int table)
{
    int count;
    table=absoluteIndex(state,table);
    pushScriptKey(state,infoName,sizeof(infoName)-1);
    readScriptRaw(state,table);
    if((count=popScriptInteger(state,1))>=0)return count;
    pushCountTable(state);
    copyScriptValue(state,table);
    readScriptRaw(state,-2);
    if((count=popScriptInteger(state,2))>=0)return count;
    for(count=1;;count++){
        readScriptIndex(state,table,count);
        if(scriptTypeAt(state,-1)==0)break;
        popScript(state,1);
    }
    popScript(state,1);
    return count-1;
}
int emptyTextBuffer(TextBuffer* buffer)
{
    U bytes=buffer->next-buffer->text;
    if(bytes==0)return 0;
    else{
        pushScriptKey(buffer->state,buffer->text,bytes);
        buffer->next=buffer->text;
        buffer->pieces++;
        return 1;
    }
}
// Joins short pieces early so that long texts are copied rarely.
void balanceTextPieces(TextBuffer* buffer)
{
    if(buffer->pieces>1){
        State* state=buffer->state;
        int joined=1;
        U total=scriptTextLength(state,-1);
        do{
            U bytes=scriptTextLength(state,-(joined+1));
            if(buffer->pieces-joined+1>=PieceLimit || total>bytes){
                total+=bytes;
                joined++;
            }else break;
        }while(joined<buffer->pieces);
        joinScriptValues(state,joined);
        buffer->pieces=buffer->pieces-joined+1;
    }
}
char* prepareTextBuffer(TextBuffer* buffer)
{
    if(emptyTextBuffer(buffer))balanceTextPieces(buffer);
    return buffer->text;
}
void appendBufferText(TextBuffer* buffer,const char* text,U bytes)
{
    while(bytes--){
        if(buffer->next>=buffer->text+PieceBytes)prepareTextBuffer(buffer);
        *buffer->next++=*text++;
    }
}
void finishTextBuffer(TextBuffer* buffer)
{
    emptyTextBuffer(buffer);
    joinScriptValues(buffer->state,buffer->pieces);
    buffer->pieces=1;
}
void appendTopText(TextBuffer* buffer)
{
    State* state=buffer->state;
    U bytes=scriptTextLength(state,-1);
    if(bytes<=U(PieceBytes-(buffer->next-buffer->text))){
        copyImage(buffer->next,scriptToText(state,-1),bytes);
        buffer->next+=bytes;
        popScript(state,1);
    }else{
        if(emptyTextBuffer(buffer))insertScriptValue(state,-2);
        buffer->pieces++;
        balanceTextPieces(buffer);
    }
}
int reportReadFailure(State* state,int nameIndex)
{
    const char* name=scriptToText(state,nameIndex)+1;
    pushScriptFormat(state,readMessage,name,errorText(*errorNumber()));
    removeScriptValue(state,nameIndex);
    return ReadFailure;
}
int loadScriptText(State* state,const char* text,U bytes,const char* label)
{
    TextChunk chunk;
    chunk.text=text;
    chunk.bytes=bytes;
    return loadScript(state,readTextChunk,&chunk,label);
}
void reportScriptFailure(State* state,int status)
{
    if(status!=0){
        pushScriptName(state,alertName);
        readScriptPair(state,GlobalsIndex);
        if(scriptTypeAt(state,-1)==6){
            insertScriptValue(state,-2);
            callScript(state,1,0);
        }else{
            writeFormat(standardFiles[0]->error,lineMessage,scriptToText(state,-2));
            popScript(state,2);
        }
    }
}
int runLoadedScript(State* state,int status);
int runScriptFile(State* state,const char* name)
{
    return runLoadedScript(state,loadScriptFile(state,name));
}
int runScriptChunk(State* state,const char* text,U bytes,const char* label)
{
    return runLoadedScript(state,loadScriptText(state,text,bytes,label));
}
int runScriptText(State* state,const char* text)
{
    return runScriptChunk(state,text,stringBytes(text),text);
}
}
}
