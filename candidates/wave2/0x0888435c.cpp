typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern void* manager_08b6a204;
extern char* nameTable_08b6a1e4;
void initManager_08b65564();
int findAnimation_0893ed4c(void*,const char*);
void removeAnimation_08ad3464(int);
}
extern "C" int handler_0888435c(ScriptThread* t){
    U arg;
    collectParameters_0886589c(t,&t->cursor,1,reinterpret_cast<int*>(&arg));
    void* manager=manager_08b6a204;
    U index;
    if(arg==0) goto zero;
    index=(U)(nameTable_08b6a1e4+arg);
    goto done;
zero: index=0;
done:
    if(!manager){ initManager_08b65564(); manager=manager_08b6a204; }
    removeAnimation_08ad3464(findAnimation_0893ed4c(manager,reinterpret_cast<const char*>(index)));
    return 0;
}
