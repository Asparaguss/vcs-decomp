#include "../memory/allocator.hpp"
#include "../script_state/script_state.hpp"
namespace clean_heap {
extern "C" {
extern Heap sceneHeap;
void releaseImage(Heap*,Byte*);
// 0887037c and 088703a4. The script callback passes its own old byte count.
// The heap tracks capacity internally. Reallocation is allowed to move.
void* resizeScriptBuffer(void* data,U oldSize,U bytes)
{
    return trimImage(&sceneHeap,data,bytes,1);
}
void freeScriptBuffer(void* data,U oldSize)
{
    releaseImage(&sceneHeap,static_cast<Byte*>(data));
}
}
}
namespace clean_script_emitter {
typedef unsigned U;
typedef clean_script_state::State ScriptState;
extern "C" {
extern const char hugeBlock[];
void scriptError(void*,const char*,...);
void throwScriptStatus(void*,int);
void* reallocateVector(ScriptState*,void*,U,U);

// 08a9d300. Capacity is measured in entries. The reallocator receives bytes.
void* growVector(void* state,void* data,int* capacity,int width,int limit,const char* message)
{
    int next=*capacity*2;
    if(next<4)next=4;
    else if(*capacity>=limit/2){
        if(*capacity<limit-4)next=limit;
        else scriptError(state,message);
    }
    data=reallocateVector(static_cast<ScriptState*>(state),data,*capacity*width,next*width);
    *capacity=next;
    return data;
}

// 08a9d3cc. Preserve both accounting writes and the original error transfers.
void* reallocateVector(ScriptState* state,void* data,U oldSize,U bytes)
{
    if(!bytes){
        if(!data)return 0;
        clean_heap::freeScriptBuffer(data,oldSize);
        data=0;
    }else if(bytes>=0xfffffffdu){
        scriptError(state,hugeBlock);
    }else{
        data=clean_heap::resizeScriptBuffer(data,oldSize,bytes);
        if(!data){
            if(!state)return 0;
            throwScriptStatus(state,4);
        }
    }
    if(state){
        state->memory->used-=oldSize;
        state->memory->used+=bytes;
    }
    return data;
}
}
}

