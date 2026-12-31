typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptParameters_08bc7408[32];
void* destinationArgument(ScriptThread*,U*,int);
int randomWord();
int probe(ScriptThread* t){
    int* out=(int*)destinationArgument(t,&t->cursor,2);
    *out=randomWord()&0xffff;
    return 0;
}
}
