typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptParameters_08bc7408[32];
void* destinationArgument(ScriptThread*,U*,int);
int randomWord();
int probe(ScriptThread* t){
    float* out=(float*)destinationArgument(t,&t->cursor,2);
    randomWord(); randomWord(); randomWord();
    int v=randomWord();
    *out=(float)(v&0xffff)*(1.f/65536.f);
    return 0;
}
}
