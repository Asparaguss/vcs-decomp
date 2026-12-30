typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
extern int scriptCounter_08bb3d4c;
int handler_8886888(){
    scriptCounter_08bb3d4c++;
    return 0;
}
}
