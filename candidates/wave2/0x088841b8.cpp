typedef unsigned U; typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; Byte pad[502]; Byte field522; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern void* manager_08b6a204;
extern char* nameTable_08b6a1e4;
void initManager_08b65564();
int findAnimation_0893ed4c(void*,const char*);
void requestAnimation_08ad3328(int,U);
}
extern "C" int handler_088841b8(ScriptThread* t){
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
    index=(U)findAnimation_0893ed4c(manager,reinterpret_cast<const char*>(index));
    if(t->field522) requestAnimation_08ad3328((int)index,2); else requestAnimation_08ad3328((int)index,0x80);
    return 0;
}
