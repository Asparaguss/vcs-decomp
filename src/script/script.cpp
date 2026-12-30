typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
struct ThreadLinks { ThreadLinks* next; ThreadLinks* previous; };
extern "C" {
extern int scriptParameters_08bc7408[32];
extern Byte* scriptBuffer;
int* resolveArgument(ScriptThread*,U*,int);

int* destinationArgument(ScriptThread* t,U* cursor,int kind){
    return resolveArgument(t,cursor,kind);
}

void writeScriptArguments(ScriptThread* t,U* cursor,short count){
    for(int i=0;i<count;++i){
        int value=scriptParameters_08bc7408[i];
        *destinationArgument(t,cursor,0)=value;
    }
}

void detachThread(ThreadLinks* t,ThreadLinks** head){
    if(t->previous)t->previous->next=t->next;
    else *head=t->next;
    if(t->next)t->next->previous=t->previous;
}

void prependThread(ThreadLinks* t,ThreadLinks** head){
    t->next=*head;
    t->previous=0;
    if(*head)(*head)->previous=t;
    *head=t;
}

int scriptOffset(ScriptThread*,Byte* ptr){ return ptr-scriptBuffer; }
}
