typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptCounter_08bb3d44;
int handler_8886860(){
    scriptCounter_08bb3d44++;
    return 0;
}
}
